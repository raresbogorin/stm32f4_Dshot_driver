#ifndef SYSTEM
#define SYSTEM

#include "hal.h"

void system_setup(void);
void systick_setup(void);
void SysTick_Handler(void);
void delay_ms(int);
uint32_t getMs(void);

#endif