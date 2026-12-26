/* Transmitter board: Nucleo-F446RE */
#ifndef BOARD_H
#define BOARD_H

#include "stm32f4xx.h"

#define BOARD_NAME   "TX Nucleo-F446"
#define SYSCLK_HZ    180000000u       /* intended clock */

/* PA5 = LD2, PC0 = debug pin (oscilloscope / logic analyser) */
#define LED_TOGGLE() (GPIOA->ODR ^= GPIO_ODR_OD5)
#define DBG_HIGH()   (GPIOC->BSRR = GPIO_BSRR_BS0)
#define DBG_LOW()    (GPIOC->BSRR = GPIO_BSRR_BR0)

void     board_init(void);            /* clock tree and pins */
uint32_t board_pclk1(void);           /* actual APB1 clock in Hz */

#endif
