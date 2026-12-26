/* Builds a frame as described in lifi_protocol.h */
#ifndef FRAME_H
#define FRAME_H

#include <stdint.h>

/* out needs LIFI_MAX_FRAME bytes; len must be 0..LIFI_MAX_DATA.
 * Returns the frame length in bytes. */
uint32_t frame_build(uint8_t *out, uint8_t type, uint8_t seq,
                     const uint8_t *data, uint32_t len);

#endif
