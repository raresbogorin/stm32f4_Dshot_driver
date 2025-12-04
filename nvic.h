#ifndef NVIC
#define NVIC
#include <stdint.h>

void nvic_irq_enable(uint8_t);
void nvic_irq_setprio(uint8_t, uint8_t);


#endif