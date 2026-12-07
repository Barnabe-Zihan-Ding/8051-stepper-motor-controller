#ifndef STEPMOTOR_DELAY_H
#define STEPMOTOR_DELAY_H

/* Start the 12 MHz/12T hardware time base. */
void delay_init(void);

/* Return one pending 1 ms tick if available. */
unsigned char delay_take_ms(void);

#endif
