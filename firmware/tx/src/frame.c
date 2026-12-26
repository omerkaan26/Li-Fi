#include "crc32.h"
#include "frame.h"
#include "lifi_protocol.h"

uint32_t frame_build(uint8_t *out, uint8_t type, uint8_t seq,
                     const uint8_t *data, uint32_t len)
{
    uint32_t n = 0u, i, crc;

    for (i = 0u; i < LIFI_PREAMBLE_LEN; i++) out[n++] = LIFI_PREAMBLE_BYTE;
    out[n++] = LIFI_SYNC0;
    out[n++] = LIFI_SYNC1;
    out[n++] = LIFI_TYPE_BYTE(type, len);
    out[n++] = seq;
    for (i = 0u; i < len; i++) out[n++] = data[i];

    crc = crc32_calc(&out[LIFI_PREAMBLE_LEN], n - LIFI_PREAMBLE_LEN);
    for (i = 0u; i < LIFI_CRC_LEN; i++) out[n++] = (uint8_t)(crc >> (24u - 8u * i));
    return n;
}
