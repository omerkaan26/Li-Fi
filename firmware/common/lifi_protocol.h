/* Li-Fi link protocol. Shared by the transmitter and the receiver:
 * change a value here and both sides follow.
 *
 * | 0x55 x4 | 0xD3 0x91 | type (1) | seq (1) | data (0..32) | CRC-32 (4) |
 *
 * Bit order : MSB first in every byte; CRC sent most significant byte first.
 * Manchester: bit 0 = LED on -> off, bit 1 = LED off -> on, 50 us per half.
 * CRC-32    : STM32 CRC unit (poly 0x04C11DB7, init 0xFFFFFFFF, no reflection,
 *             no final XOR), bytes packed big-endian into 32-bit words.
 *             Covers sync..end of data. If that length is not a multiple of 4,
 *             both sides pad with 0x00 for the calculation only; the padding
 *             is never sent.
 */
#ifndef LIFI_PROTOCOL_H
#define LIFI_PROTOCOL_H

#define LIFI_PREAMBLE_BYTE    0x55u
#define LIFI_PREAMBLE_LEN     4u
#define LIFI_SYNC0            0xD3u
#define LIFI_SYNC1            0x91u
#define LIFI_MAX_DATA         32u
#define LIFI_CRC_LEN          4u
#define LIFI_OVERHEAD         12u   /* preamble + sync + type + seq + CRC */
#define LIFI_MAX_FRAME        (LIFI_OVERHEAD + LIFI_MAX_DATA)

#define LIFI_REPEATS          3u    /* copies sent of each message */
#define LIFI_GAP_MS           2u    /* LED off after each copy, at least */
#define LIFI_HALF_BIT_US      50u
#define LIFI_HEARTBEAT_MS     1000u /* transmitter idle period */
#define LIFI_LINK_TIMEOUT_MS  3000u /* receiver fail-safe */

/* Type byte: bits 7..6 = message type, bits 5..0 = data length (0..32) */
#define LIFI_TYPE_TEXT        0u
#define LIFI_TYPE_COMMAND     1u
#define LIFI_TYPE_TEST        2u
#define LIFI_TYPE_HEARTBEAT   3u

#define LIFI_TYPE_BYTE(type, len)  ((uint8_t)(((type) << 6) | ((len) & 0x3Fu)))
#define LIFI_GET_TYPE(b)           ((uint8_t)((b) >> 6))
#define LIFI_GET_LEN(b)            ((uint8_t)((b) & 0x3Fu))

#endif
