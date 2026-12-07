#ifndef STEPMOTOR_DISPLAY_H
#define STEPMOTOR_DISPLAY_H

/* Initialize both cascaded 74HC595s with outputs initially disabled. */
void display_init(void);

/* Latch 'F', 'r' or 'S' on the lower digit and the selected gear on the upper digit. */
void display_update(char direction, unsigned char gear);

#endif
