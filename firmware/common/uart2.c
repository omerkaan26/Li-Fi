#include "board.h"
#include "ring.h"
#include "uart2.h"

volatile uint32_t uart2_errors;
volatile uint32_t uart2_dropped;

static ring_t rx_ring, tx_ring;

void uart2_init(uint32_t pclk1_hz, uint32_t baud)
{
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    (void)RCC->APB1ENR;                              /* wait for the clock */

    USART2->CR1 = 0;
    USART2->CR2 = 0;                                 /* 1 stop bit */
    USART2->CR3 = 0;
    USART2->BRR = (pclk1_hz + baud / 2u) / baud;     /* 16x oversampling, rounded */
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;

    NVIC_SetPriority(USART2_IRQn, 2);                /* 0..1 kept for the optical link */
    NVIC_EnableIRQ(USART2_IRQn);
}

void USART2_IRQHandler(void)
{
    uint32_t sr = USART2->SR;

    if (sr & (USART_SR_RXNE | USART_SR_ORE)) {
        uint8_t c = (uint8_t)USART2->DR;             /* SR then DR clears the flags */
        if (sr & (USART_SR_ORE | USART_SR_FE | USART_SR_NE)) uart2_errors++;
        if ((sr & USART_SR_RXNE) && !ring_put(&rx_ring, c)) uart2_dropped++;
    }

    if ((sr & USART_SR_TXE) && (USART2->CR1 & USART_CR1_TXEIE)) {
        uint8_t c;
        if (ring_get(&tx_ring, &c)) USART2->DR = c;
        else                        USART2->CR1 &= ~USART_CR1_TXEIE;
    }
}

int uart2_getc(uint8_t *c)
{
    return ring_get(&rx_ring, c);
}

void uart2_putc(uint8_t c)
{
    while (!ring_put(&tx_ring, c)) { }
    USART2->CR1 |= USART_CR1_TXEIE;
}

void uart2_puts(const char *s)
{
    while (*s) uart2_putc((uint8_t)*s++);
}

void uart2_putu(uint32_t v)
{
    char buf[10];
    int  n = 0;
    do { buf[n++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (n) uart2_putc((uint8_t)buf[--n]);
}

void uart2_puthex32(uint32_t v)
{
    int shift;
    for (shift = 28; shift >= 0; shift -= 4) {
        uart2_putc((uint8_t)"0123456789ABCDEF"[(v >> shift) & 0xFu]);
    }
}
