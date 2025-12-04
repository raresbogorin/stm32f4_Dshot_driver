#include "hal.h"
#include "ssd1306.h"


void pwm_setup(void)
{
    //enable clock on pin A6 and TIM3
    RCC_AHB1ENR |= (1<<0);
    RCC_APB1ENR |= (1<<1);

    //alt function mode on pin A6
    GPIOA_MODER |= (2<<12);
    GPIOA_AFRL |= (2<<24);

    //setup TIM3
    TIM3_CCMR1 |= (6<<4);
    TIM3_CCMR1 |= (0<<0);

    TIM3_CCR1 |= (0b0000111111111111<<0);
    TIM3_CCER |= (1<<0);

    TIM3_ARR |= 65535;

    TIM3_CR1 |= (1<<0);
}
