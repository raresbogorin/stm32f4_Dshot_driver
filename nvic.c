#include "nvic.h"
#include "hal.h"

inline void nvic_irq_enable(uint8_t n)
{
    int i = n/32;
    volatile uint32_t* nvic_iser = ((volatile uint32_t*) (NVIC_ISER_BASE + 4*i));
    *nvic_iser |= (1<<(n%32));
}

inline void nvic_irq_setprio(uint8_t n, uint8_t prio)
{
    int i = n/4;
    volatile uint32_t* nvic_ipri = ((volatile uint32_t*) (NVIC_IPRI_BASE + 4*i));
    *nvic_ipri = (prio<<((n%4)*8));
}