#include <reg52.h>
#include "display.h"

/*
 * The two 74HC595s share a shift clock and a latch clock. The MCU sends
 * the direction pattern first, which reaches the downstream chip through Q7'.
 * The gear pattern remains in the upstream chip. A single STCP rising
 * edge exposes both segment bytes, so no mixed display frame is visible.
 */
sbit segment_data = P2 ^ 0;
sbit shift_clock = P2 ^ 1;
sbit latch_clock = P2 ^ 2;
sbit disable_outputs = P2 ^ 3;

/* Common-cathode segment codes, bit 0 = a through bit 6 = g. */
static const unsigned char code gear_patterns[3] = {0x06, 0x5B, 0x4F};
static unsigned char last_direction;
static unsigned char last_gear;

static void shift_byte(unsigned char pattern)
{
    unsigned char n;
    for (n = 0; n < 8; ++n) {
        segment_data = (pattern & 0x80) != 0;
        shift_clock = 1;
        shift_clock = 0;
        pattern <<= 1;
    }
}

/* /OE defaults high after reset and keeps the outputs inactive while
 * the first pattern is shifted and latched. Start with S1 already valid
 * before enabling the outputs to avoid a startup flash.
 */
void display_init(void)
{
    disable_outputs = 1;
    shift_clock = 0;
    latch_clock = 0;
    last_direction = 0;
    last_gear = 0;
    display_update('S', 1);
    disable_outputs = 0;
}

/* Status is updated only when its visual representation changes.
 * Direction is the motor's actual state. The digit is the selected gear
 * even while the ramp has not yet reached its target speed.
 */
void display_update(char direction, unsigned char gear)
{
    unsigned char direction_pattern;

    if (direction == last_direction && gear == last_gear) {
        return;
    }
    direction_pattern = 0x6D;
    if (direction == 'F') {
        direction_pattern = 0x71;
    } else if (direction == 'r') {
        direction_pattern = 0x50;
    }

    /* The downstream chip drives direction. Rising STCP updates both digits. */
    shift_byte(direction_pattern);
    shift_byte(gear_patterns[gear - 1]);
    latch_clock = 1;
    latch_clock = 0;
    last_direction = direction;
    last_gear = gear;
}
