/* Interrupt-driven USART2, 8N1. On both boards USART2 is the PC link and has
 * the same registers, so the driver is shared; pins are set up in board.c. */
#ifndef UART2_H
#define UART2_H

#include <stdint.h>

extern volatile uint32_t uart2_errors;   /* overrun / framing / noise */
extern volatile uint32_t uart2_dropped;  /* RX buffer was full */

void uart2_init(uint32_t pclk1_hz, uint32_t baud);
int  uart2_getc(uint8_t *c);             /* 0 if nothing was received */
void uart2_putc(uint8_t c);              /* waits while the TX buffer is full */
void uart2_puts(const char *s);
void uart2_putu(uint32_t v);             /* unsigned decimal */
void uart2_puthex32(uint32_t v);         /* 8 hex digits */

#endif
