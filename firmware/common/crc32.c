#include "board.h"
#include "crc32.h"

uint32_t crc32_calc(const uint8_t *data, uint32_t len)
{
    uint32_t i, k, word;

    CRC->CR = CRC_CR_RESET;                      /* DR = 0xFFFFFFFF */
    for (i = 0u; i < len; i += 4u) {
        word = 0u;
        for (k = 0u; k < 4u; k++) {              /* big-endian, 0x00 padding */
            word = (word << 8) | ((i + k < len) ? data[i + k] : 0u);
        }
        CRC->DR = word;
    }
    return CRC->DR;
}
