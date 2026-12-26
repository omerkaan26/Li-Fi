/* Byte ring buffer for one producer and one consumer (ISR <-> main loop).
 * Each index is written by one side only, so no interrupt masking is needed. */
#ifndef RING_H
#define RING_H

#include <stdint.h>

#define RING_SIZE 512u              /* must be a power of two */

typedef struct {
    volatile uint16_t head;         /* written by the producer */
    volatile uint16_t tail;         /* written by the consumer */
    volatile uint8_t  buf[RING_SIZE];
} ring_t;

/* Returns 0 if the buffer is full (byte not stored). */
static inline int ring_put(ring_t *r, uint8_t b)
{
    uint16_t head = r->head;
    if ((uint16_t)(head - r->tail) == RING_SIZE) return 0;
    r->buf[head & (RING_SIZE - 1u)] = b;
    r->head = (uint16_t)(head + 1u);
    return 1;
}

/* Returns 0 if the buffer is empty. */
static inline int ring_get(ring_t *r, uint8_t *b)
{
    uint16_t tail = r->tail;
    if (r->head == tail) return 0;
    *b = r->buf[tail & (RING_SIZE - 1u)];
    r->tail = (uint16_t)(tail + 1u);
    return 1;
}

#endif
