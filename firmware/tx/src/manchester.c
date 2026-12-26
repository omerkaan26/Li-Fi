#include "board.h"
#include "lifi_protocol.h"
#include "manchester.h"

#define TIM2_CLK_HZ   90000000u       /* APB1 timer clock = 2 x 45 MHz */
#define HALF_BIT_HZ   (1000000u / LIFI_HALF_BIT_US)

static uint8_t           buf[LIFI_MAX_FRAME];
static uint32_t          buf_len;
static volatile uint32_t active;      /* 1 while there are bits to send */
static volatile uint32_t loop;        /* 1 = start again at the end of buf */

/* Used by the interrupt only, except in start() while it is not active */
static uint32_t pos, mask, second_half;

/* Level of the next half bit */
static uint32_t next_half_bit(void)
{
    uint32_t bit;

    if (!active) return 0u;
    bit = (buf[pos] & mask) ? 1u : 0u;

    if (!second_half) {
        second_half = 1u;
        return !bit;
    }
    second_half = 0u;
    mask >>= 1;
    if (mask == 0u) {
        mask = 0x80u;
        if (++pos == buf_len) {
            pos = 0u;
            if (!loop) active = 0u;
        }
    }
    return bit;
}

void TIM2_IRQHandler(void)
{
    static uint32_t level;

    /* The level was worked out in the previous interrupt, so the edge always
     * comes at the same time after the timer event. */
    GPIOA->BSRR = level ? GPIO_BSRR_BS0 : GPIO_BSRR_BR0;
    DBG_HIGH();
    TIM2->SR = ~TIM_SR_UIF;
    level = next_half_bit();
    DBG_LOW();
}

static void start(uint32_t len, uint32_t repeat)
{
    buf_len = len;
    pos = 0u;
    mask = 0x80u;
    second_half = 0u;
    loop = repeat;
    active = 1u;                      /* last: the interrupt starts here */
}

void manchester_init(void)
{
    /* PA0: push-pull output, low */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC->AHB1ENR;
    GPIOA->BSRR = GPIO_BSRR_BR0;
    GPIOA->MODER = (GPIOA->MODER & ~GPIO_MODER_MODER0) | GPIO_MODER_MODER0_0;

    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;
    TIM2->PSC = 0u;
    TIM2->ARR = TIM2_CLK_HZ / HALF_BIT_HZ - 1u;       /* 4499 */
    TIM2->EGR = TIM_EGR_UG;
    TIM2->SR = 0u;
    TIM2->DIER = TIM_DIER_UIE;
    NVIC_SetPriority(TIM2_IRQn, 0);                   /* highest: bit timing */
    NVIC_EnableIRQ(TIM2_IRQn);
    TIM2->CR1 = TIM_CR1_CEN;
}

int manchester_busy(void)
{
    return active != 0u;
}

int manchester_send(const uint8_t *data, uint32_t len)
{
    uint32_t i;

    if (active || len == 0u || len > LIFI_MAX_FRAME) return 0;
    for (i = 0u; i < len; i++) buf[i] = data[i];
    start(len, 0u);
    return 1;
}

void manchester_stop(void)
{
    loop = 0u;                        /* finish the current byte, then stop */
    while (active) { }
}

void manchester_repeat(uint8_t byte)
{
    manchester_stop();
    buf[0] = byte;
    start(1u, 1u);
}
