#ifndef STEPMOTOR_MOTOR_H
#define STEPMOTOR_MOTOR_H

/* Values returned by motor_motion() describe actual motion. */
#define MOTOR_STOPPED 0
#define MOTOR_FORWARD 1
#define MOTOR_REVERSE 2

/* Set safe output levels and configure Timer 2. */
void motor_init(void);

/* Start at the lowest speed, then ramp to the selected gear. */
void motor_start(void);

/* Stop immediately and release all four windings. */
void motor_stop(void);

/* Toggle the requested direction. A running motor slows before reversing. */
void motor_toggle_direction(void);

/* Set the target to gear 1, 2 or 3. */
void motor_set_gear(unsigned char gear);

/* Advance ramp and reversal timing once per millisecond. */
void motor_service_ms(void);

/* Return one of the MOTOR_* motion values for the status display. */
unsigned char motor_motion(void);

#endif
