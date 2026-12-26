#include "board.h"

/* HSE (8 MHz from the ST-LINK MCO, bypass) -> PLL -> 180 MHz.
 * APB1 = 45 MHz (its timers run at 90 MHz), APB2 = 90 MHz.
 * If HSE does not start the chip stays on HSI 16 MHz; main() reports it. */
static void clock_init(void)
{
    uint32_t timeout = 100000u;

    RCC->CR |= RCC_CR_HSEBYP;
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY)) {
        if (--timeout == 0u) return;
    }

    /* Voltage scale 1: required for 180 MHz, set before the PLL is on */
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    (void)RCC->APB1ENR;
    PWR->CR |= PWR_CR_VOS;

    /* VCO in = 8 / 4 = 2 MHz, VCO = 2 * 180 = 360 MHz, SYSCLK = 360 / 2 */
    RCC->PLLCFGR = (4u   << RCC_PLLCFGR_PLLM_Pos)
                 | (180u << RCC_PLLCFGR_PLLN_Pos)
                 | (0u   << RCC_PLLCFGR_PLLP_Pos)    /* 0 means divide by 2 */
                 | RCC_PLLCFGR_PLLSRC_HSE
                 | (8u   << RCC_PLLCFGR_PLLQ_Pos)
                 | (2u   << RCC_PLLCFGR_PLLR_Pos);
    RCC->CR |= RCC_CR_PLLON;

    /* Over-drive: required above 168 MHz */
    PWR->CR |= PWR_CR_ODEN;
    while (!(PWR->CSR & PWR_CSR_ODRDY)) { }
    PWR->CR |= PWR_CR_ODSWEN;
    while (!(PWR->CSR & PWR_CSR_ODSWRDY)) { }

    /* 5 wait states at 180 MHz / 3.3 V, before the clock goes up */
    FLASH->ACR = FLASH_ACR_LATENCY_5WS | FLASH_ACR_PRFTEN
               | FLASH_ACR_ICEN | FLASH_ACR_DCEN;
    while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_5WS) { }

    while (!(RCC->CR & RCC_CR_PLLRDY)) { }
    RCC->CFGR = RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV4 | RCC_CFGR_PPRE2_DIV2;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) { }
}

static void pins_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN | RCC_AHB1ENR_CRCEN;
    (void)RCC->AHB1ENR;

    /* PA5 output (LD2), PA2 / PA3 alternate function */
    GPIOA->MODER = (GPIOA->MODER
                    & ~(GPIO_MODER_MODER2 | GPIO_MODER_MODER3 | GPIO_MODER_MODER5))
                 | GPIO_MODER_MODER2_1 | GPIO_MODER_MODER3_1 | GPIO_MODER_MODER5_0;

    /* AF7 = USART2 TX / RX, to the ST-LINK virtual COM port */
    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(GPIO_AFRL_AFSEL2 | GPIO_AFRL_AFSEL3))
                  | (7u << GPIO_AFRL_AFSEL2_Pos) | (7u << GPIO_AFRL_AFSEL3_Pos);

    /* PC0 output (debug) */
    GPIOC->MODER = (GPIOC->MODER & ~GPIO_MODER_MODER0) | GPIO_MODER_MODER0_0;
}

void board_init(void)
{
    clock_init();
    SystemCoreClockUpdate();
    pins_init();
}

uint32_t board_pclk1(void)
{
    return SystemCoreClock
           >> APBPrescTable[(RCC->CFGR & RCC_CFGR_PPRE1) >> RCC_CFGR_PPRE1_Pos];
}
