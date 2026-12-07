#include <reg52.h>
#include "motor.h"

/*
 * Timer 2 runs in 16-bit auto-reload mode. The step frequency is independent
 * of key scanning, serial display writes and main-loop execution time.
 * The high interrupt priority bounds delay from the periodic Timer 0 ISR.
 * Only the Timer 2 ISR advances the phase while the motor is running.
 * Main may write the phase index only after disabling the step timer.
 */
#define MIN_RPM 5
#define MAX_RPM 30
#define RAMP_STEP_MS 20
#define REVERSE_HOLD_MS 100

#define IDLE 0
#define RUNNING 1
#define HOLDING 2

/* P1.0..P1.3 drive inverting buffers. 1 at the MCU releases a phase. */
static const unsigned char code phase_masks[8] = {
    0x01, 0x03, 0x02, 0x06, 0x04, 0x0C, 0x08, 0x09
};
static const unsigned char code gear_rpm[3] = {5, 15, 30};

/* Rounded microseconds per half-step at 4096 half-steps/output revolution.
   The table avoids division in either interrupt handler. */
static const unsigned int code step_period_us[MAX_RPM - MIN_RPM + 1] = {
    2930, 2441, 2093, 1831, 1628, 1465, 1332,
    1221, 1127, 1046, 977, 916, 862, 814,
    771, 732, 698, 666, 637, 610, 586,
    563, 543, 523, 505, 488
};

/* The step ISR owns the phase index while Timer 2 is running. */
static volatile unsigned char phase_index;
static volatile unsigned char reversed;
static volatile unsigned int requested_reload;
/* The foreground owns the motion state and software ramp counters.
 * 'reversed' and 'requested_reload' are the only commands consumed by
 * the step ISR. The former is committed while the timer is stopped.
 * A pending speed change changes the reload period, not the current phase.
 */
static unsigned char state;
static unsigned char desired_reverse;
static unsigned char target_rpm;
static unsigned char current_rpm;
static unsigned char ramp_elapsed;
static unsigned char hold_elapsed;

static void energize_phase(void)
{
    P1 = 0xFF ^ phase_masks[phase_index];
}

static unsigned int reload_for(unsigned char rpm)
{
    return 0U - step_period_us[rpm - MIN_RPM];
}

static void publish_speed(void)
{
    unsigned int reload_value;
    unsigned char old_et2;

    reload_value = reload_for(current_rpm);
    /* The ISR only reads a complete 16-bit request. */
    old_et2 = ET2;
    ET2 = 0;
    requested_reload = reload_value;
    ET2 = old_et2;
}

/* Reuse the current index after a normal stop. During a reversal hold,
 * the existing phase remains energized, so start with the adjacent
 * reverse phase when the hold expires. This avoids a discontinuous
 * jump in the mechanical excitation sequence.
 */
static void begin_motion(unsigned char after_reversal)
{
    /* This path starts with Timer 2 stopped. It owns the phase index. */
    reversed = desired_reverse;
    current_rpm = MIN_RPM;
    ramp_elapsed = 0;
    requested_reload = reload_for(current_rpm);
    RCAP2H = requested_reload >> 8;
    RCAP2L = requested_reload & 0xFF;
    TH2 = RCAP2H;
    TL2 = RCAP2L;
    TF2 = 0;
    if (after_reversal) {
        phase_index = (phase_index + (reversed ? 7 : 1)) & 0x07;
    }
    energize_phase();
    state = RUNNING;
    ET2 = 1;
    TR2 = 1;
}

static void halt_steps(void)
{
    ET2 = 0;
    TR2 = 0;
    TF2 = 0;
}

void motor_init(void)
{
    P1 = 0xFF;
    T2CON = 0x00;
    PT2 = 1;
    halt_steps();
    phase_index = 0;
    reversed = 0;
    desired_reverse = 0;
    target_rpm = MIN_RPM;
    state = IDLE;
}

void motor_start(void)
{
    if (state == IDLE) {
        begin_motion(0);
    }
}

void motor_stop(void)
{
    halt_steps();
    P1 = 0xFF;
    state = IDLE;
}

void motor_toggle_direction(void)
{
    desired_reverse ^= 1;
}

void motor_set_gear(unsigned char gear)
{
    if (gear >= 1 && gear <= 3) {
        target_rpm = gear_rpm[gear - 1];
    }
}

/* The state machine handles velocity commands separately from stepping.
 * A new direction at speed first changes the effective target to 5 rpm.
 * Once at that speed, an energized 100 ms pause precedes the new direction.
 * The requested direction can still change while decelerating or holding.
 * STOP releases all windings immediately, including during this pause.
 */
void motor_service_ms(void)
{
    unsigned char goal;

    if (state == IDLE) {
        return;
    }
    if (state == HOLDING) {
        if (++hold_elapsed >= REVERSE_HOLD_MS) {
            begin_motion(1);
        }
        return;
    }
    if (reversed != desired_reverse && current_rpm == MIN_RPM) {
        /* Keep the last phase energized during the reversal dwell. */
        halt_steps();
        hold_elapsed = 0;
        state = HOLDING;
        return;
    }
    if (++ramp_elapsed < RAMP_STEP_MS) {
        return;
    }
    ramp_elapsed = 0;
    goal = (reversed == desired_reverse) ? target_rpm : MIN_RPM;
    if (current_rpm != goal) {
        if (current_rpm < goal) {
            ++current_rpm;
        } else {
            --current_rpm;
        }
        publish_speed();
    }
}

unsigned char motor_motion(void)
{
    if (state != RUNNING) {
        return MOTOR_STOPPED;
    }
    return reversed ? MOTOR_REVERSE : MOTOR_FORWARD;
}

void timer2_isr(void) interrupt 5 using 1
{
    TF2 = 0;
    /* The current period is already running. This sets the next reload. */
    RCAP2H = requested_reload >> 8;
    RCAP2L = requested_reload & 0xFF;
    phase_index = (phase_index + (reversed ? 7 : 1)) & 0x07;
    P1 = 0xFF ^ phase_masks[phase_index];
}
