#include <reg52.h>
#include "delay.h"

/*
 * The clock on a standard 12T 8052 advances one count per microsecond
 * at 12 MHz. Timer 0 mode 2 reloads 0x06 and overflows every 250 us.
 * Four overflows give one millisecond without software reload overhead.
 */
static unsigned char quarter_ticks;
static volatile unsigned char pending_ms;

void delay_init(void)
{
    TR0 = 0;
    TMOD = (TMOD & 0xF0) | 0x02;
    TH0 = 6;
    TL0 = 6;
    TF0 = 0;
    quarter_ticks = 0;
    pending_ms = 0;
    ET0 = 1;
    TR0 = 1;
    EA = 1;
}

/* Leave Timer 2 enabled while taking a tick. Its deadlines are shorter
 * than the main loop's millisecond service interval.
 * Ticks are counted rather than represented by a single flag. If a
 * foreground action delays a poll, the next poll can consume its backlog.
 */
unsigned char delay_take_ms(void)
{
    unsigned char ready;
    /* Protect the read/decrement pair with only Timer 0 masked. */
    ET0 = 0;
    ready = pending_ms != 0;
    if (ready) {
        --pending_ms;
    }
    ET0 = 1;
    return ready;
}

/* The saturation guard prevents wraparound to zero if the foreground
 * consumer is delayed while interrupts still run. Each normal millisecond is retained.
 * Timer 0 clears TF0 on entry to this interrupt.
 */
void timer0_isr(void) interrupt 1 using 2
{
    if (++quarter_ticks == 4) {
        quarter_ticks = 0;
        if (pending_ms != 255) {
            ++pending_ms;
        }
    }
}
