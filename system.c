#include "system.h"

static volatile uint32_t counter = 0;


void system_setup(void)
{
	/* turn on clock on GPIOA */
    ///*
    //FLASH and PLL config
    RCC_CR |= (1 << 16);
    while(!(RCC_CR & (1 << 17)));

    //set pll input as HSE
    RCC_PLLCFGR &= ~(PPL_CFGR_MASK);
    RCC_PLLCFGR |= (1<<22);

    //set M N P
    RCC_PLLCFGR &= ~(0x3F);
    RCC_PLLCFGR |= (25 << 0);

    RCC_PLLCFGR &= ~(0x7FC0);
    RCC_PLLCFGR |= (400 << 6);

    RCC_PLLCFGR |= (1 << 16);

    //Enable PLL, lock it
    RCC_CR |= (1 << 24);
    while(!(RCC_CR & (1 << 25)));

    //set pwr register
    //enable clock on pwr
    RCC_APB1ENR |= (1<<28);
    PWR_CR &= ~(3<<14);
    PWR_CR |= (3<<14);

    //set wait states for flash
    FLASH_ACR |= (3 << 0);

    //prescalers
    //AHB 100MHz
    RCC_CFGR &= ~(15<<4);
    RCC_CFGR |= (0<<7);

    //APB1 low speed 50MHz
    RCC_CFGR &= ~(7<<10);
    // RCC_CFGR |= (1<<12);
    RCC_CFGR |= (5<<10);

    //APB2 high speed 100MHz
    RCC_CFGR &= ~(7<<13);
    RCC_CFGR |= (0<<15);


    //PLL enable
    RCC_CFGR |= (2<<0);
    while(!(RCC_CFGR & (1 << 3)));


    //HSE 25 MHz test
    // RCC_CR |= (1 << 16);
    // while(!(RCC_CR & (1 << 17)));
    // RCC_CFGR |= (1<<0);
	
	//enable fpu
    FPU_CPACR |= (15<<20);
}

void systick_setup(void)
{
    SYSTICK_LOAD = ((CLOCK_SPEED/1000) - 1);
    SYSTICK_VAL = 0;
    SYSTICK_CTRL |= (1<<1) | (1<<0) | (1<<2);
}
void SysTick_Handler(void)
{
    ++counter;
}
void delay_ms(int time_ms)
{
    uint32_t time_now = counter;
    while(counter < time_now+time_ms);
}

uint32_t getMs(void){
    return counter;
}