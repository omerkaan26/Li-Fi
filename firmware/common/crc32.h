/* CRC-32 with the STM32 CRC unit (same unit on F1 and F4); see lifi_protocol.h
 * for the rules. The unit's clock is enabled in board.c. Main loop only. */
#ifndef CRC32_H
#define CRC32_H

#include <stdint.h>

uint32_t crc32_calc(const uint8_t *data, uint32_t len);

#endif
