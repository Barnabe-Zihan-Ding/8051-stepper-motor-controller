#ifndef STEPMOTOR_KEY_H
#define STEPMOTOR_KEY_H

#define KEY_START 0x01
#define KEY_STOP 0x02
#define KEY_DIRECTION 0x04
#define KEY_SPEED 0x08

/* Configure P3.0 through P3.3 as active-low inputs. */
void key_init(void);

/* Sample the four keys each millisecond and return newly pressed keys. */
unsigned char key_scan_ms(void);

#endif
