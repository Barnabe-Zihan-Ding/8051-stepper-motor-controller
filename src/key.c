#include <reg52.h>
#include "key.h"

/*
 * P3 is quasi-bidirectional. Writing 1 to its latch lets the switches
 * pull the pins to ground. The GPIO read is inverted into a pressed mask.
 * Each switch has its own counter so two concurrent key presses do not
 * reset one another's debounce state.
 */
#define KEY_COUNT 4
#define DEBOUNCE_MS 20

static unsigned char stable_keys;
static unsigned char differing_samples[KEY_COUNT];

void key_init(void)
{
    unsigned char i;
    P3 = 0xFF;
    stable_keys = 0;
    for (i = 0; i < KEY_COUNT; ++i) {
        differing_samples[i] = 0;
    }
}

/* Qualify both falling and rising transitions. Emit an event only for
 * the stable press; the release rearms the key for its next press.
 * Holding SPEED or DIR therefore produces a single change. Holding STOP
 * guards against a later START press until the STOP release qualifies.
 */
unsigned char key_scan_ms(void)
{
    unsigned char pressed;
    unsigned char events;
    unsigned char mask;
    unsigned char i;

    pressed = (~P3) & 0x0F;
    events = 0;
    mask = 1;
    for (i = 0; i < KEY_COUNT; ++i) {
        /* Count only consecutive samples that differ from the stable state. */
        if (((pressed ^ stable_keys) & mask) == 0) {
            differing_samples[i] = 0;
        } else if (++differing_samples[i] == DEBOUNCE_MS) {
            differing_samples[i] = 0;
            stable_keys ^= mask;
            events |= pressed & mask;
        }
        mask <<= 1;
    }
    /* A held STOP also suppresses later START or other motion requests. */
    return (stable_keys & KEY_STOP) ? KEY_STOP : events;
}
