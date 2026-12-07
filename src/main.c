#include "delay.h"
#include "display.h"
#include "key.h"
#include "motor.h"

/*
 * Main coordinates key events, motor policy and the display.
 * Timer ISRs supply pacing inside the modules. Main owns the selected gear
 * and reads actual motion through the motor API. No SFR is touched here.
 * Initializing the outputs before starting the time base gives the first
 * sample a defined motor state and display frame.
 */
void main(void)
{
    unsigned char events;
    unsigned char gear;
    unsigned char motion;
    char direction;

    motor_init();
    key_init();
    display_init();
    delay_init();
    gear = 1;

    while (1) {
        if (!delay_take_ms()) {
            continue;
        }
        /* A simultaneous STOP prevents every other command for this tick.
         * DIR and SPEED apply before START, so a combined selection/start
         * begins with the requested direction and target.
         * Once events are applied, run the ramp before reading motion.
         */
        events = key_scan_ms();
        if (events & KEY_STOP) {
            motor_stop();
        } else {
            if (events & KEY_DIRECTION) {
                motor_toggle_direction();
            }
            if (events & KEY_SPEED) {
                gear = (gear == 3) ? 1 : gear + 1;
                motor_set_gear(gear);
            }
            if (events & KEY_START) {
                motor_start();
            }
        }
        motor_service_ms();
        motion = motor_motion();
        direction = (motion == MOTOR_FORWARD) ? 'F' : 'S';
        if (motion == MOTOR_REVERSE) {
            direction = 'r';
        }
        display_update(direction, gear);
    }
}
