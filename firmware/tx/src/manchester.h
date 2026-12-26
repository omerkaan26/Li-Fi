/* Manchester transmitter on PA0: 10 kbps, MSB first.
 * The TIM2 update interrupt runs at 20 kHz and puts one half bit on the pin.
 * Bit 0 = high -> low, bit 1 = low -> high. The pin is low (LED off) when idle. */
#ifndef MANCHESTER_H
#define MANCHESTER_H

#include <stdint.h>

void manchester_init(void);

/* Send len bytes once (1..LIFI_MAX_FRAME). The data is copied.
 * Returns 0 if a transmission is still running or len is not valid. */
int  manchester_send(const uint8_t *data, uint32_t len);
int  manchester_busy(void);

/* Test signal: repeat one byte without gaps until manchester_stop(). */
void manchester_repeat(uint8_t byte);
void manchester_stop(void);

#endif
