#include <ch32v00x.h>

#define SYSCLK_HZ        48000000UL
#define TIMER_INPUT_HZ   12000UL
#define TIM_PSC          ((SYSCLK_HZ / TIMER_INPUT_HZ) - 1)
#define ARR_50HZ         ((TIMER_INPUT_HZ / (2 * 50)) - 1)
#define ARR_60HZ         ((TIMER_INPUT_HZ / (2 * 60)) - 1)

/* HSITRIM is 5 bits in RCC->CTLR[7:3].
   Reset value appears to be 16, try lower values if your frequency is slightly high. */
#define HSI_TRIM_VALUE   12u

int main(void) {
    /* Apply HSI trim */
    RCC->CTLR = (RCC->CTLR & ~RCC_HSITRIM) | ((HSI_TRIM_VALUE << 3) & RCC_HSITRIM);

    RCC->APB2PCENR |= RCC_AFIOEN | RCC_IOPAEN | RCC_IOPCEN | RCC_TIM1EN;

    GPIOA->CFGLR = (GPIOA->CFGLR & ~(0xFu << (1 * 4))) | (0x9u << (1 * 4));
    GPIOC->CFGLR = (GPIOC->CFGLR & ~(0xFu << (1 * 4))) | (0x8u << (1 * 4));
    GPIOC->BSHR  = GPIO_BSHR_BS1;

    TIM1->CTLR1   = 0;
    TIM1->CCER    = 0;
    TIM1->PSC     = TIM_PSC;
    TIM1->ATRLR   = (GPIOC->INDR & GPIO_INDR_IDR1) ? ARR_50HZ : ARR_60HZ;
    TIM1->CH2CVR  = 1;
    TIM1->CHCTLR1 = (TIM1->CHCTLR1 & ~(7u << 12)) | (3u << 12);
    TIM1->CCER    = TIM_CC2E;
    TIM1->BDTR    = TIM_MOE;
    TIM1->SWEVGR  = TIM_UG;
    TIM1->CTLR1   = TIM_CEN;

    while (1) { }
}
