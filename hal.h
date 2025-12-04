#ifndef HAL
#define HAL

#include <stdint.h>


#define CLOCK_SPEED 100000000

#define RCC_BASE   0x40023800
#define DMA1_BASE  0x40026000
#define SYSTICK_BASE 0xE000E010
#define USART1_BASE 0x40011000
#define USART6_BASE 0x40011400
#define I2C1_BASE  0x40005400
#define SPI1_BASE  0x40013000
#define GPIOB_BASE 0x40020400
#define GPIOA_BASE 0x40020000
#define GPIOC_BASE 0x40020800
#define FLASH_BASE 0x40023C00
#define TIM3_BASE  0x40000400
#define TIM2_BASE  0x40000000
#define TIM5_BASE  0x40000C00
#define PWR_BASE   0x40007000
#define ADC_BASE   0x40012000

#define NVIC_ISER_BASE 0xE000E100
#define NVIC_ICER_BASE 0XE000E180
#define NVIC_IPRI_BASE 0xE000E400


#define FPU_CPACR *((volatile uint32_t*) (0xE000ED88))


#define FLASH_ACR *((volatile uint32_t*) (FLASH_BASE+0x00))
#define PWR_CR    *((volatile uint32_t*) (PWR_BASE+0x00))


//RCC
#define RCC_AHB1ENR     *((volatile uint32_t*) (RCC_BASE+0x30))
#define RCC_APB1ENR     *((volatile uint32_t*) (RCC_BASE+0x40))
#define RCC_APB2ENR     *((volatile uint32_t*) (RCC_BASE+0x44))
#define RCC_CR          *((volatile uint32_t*) (RCC_BASE+0x00))
#define RCC_PLLCFGR     *((volatile uint32_t*) (RCC_BASE+0x04))
#define RCC_CFGR        *((volatile uint32_t*) (RCC_BASE+0x08))
#define RCC_APB1RSTR    *((volatile uint32_t*) (RCC_BASE+0x20))
#define PPL_CFGR_MASK 0xF437FFF


//ADC
#define ADC_SR          *((volatile uint32_t*) (ADC_BASE+0x00))
#define ADC_CR1         *((volatile uint32_t*) (ADC_BASE+0x04))
#define ADC_CR2         *((volatile uint32_t*) (ADC_BASE+0x08))
#define ADC_SMPR1       *((volatile uint32_t*) (ADC_BASE+0x0C))
#define ADC_SMPR2       *((volatile uint32_t*) (ADC_BASE+0x10))
#define ADC_DR          *((volatile uint32_t*) (ADC_BASE+0x4C))
#define ADC_CCR         *((volatile uint32_t*) (ADC_BASE + 0x300 + 0x04))
#define ADC_SQR3        *((volatile uint32_t*) (ADC_BASE+0x34))

//DMA1
#define DMA1_LISR       *((volatile uint32_t*) (DMA1_BASE+0x00))
#define DMA1_HISR       *((volatile uint32_t*) (DMA1_BASE+0x04))
#define DMA1_LIFCR      *((volatile uint32_t*) (DMA1_BASE+0x08))
#define DMA1_HIFCR      *((volatile uint32_t*) (DMA1_BASE+0x0C))
#define DMA1_S5CR       *((volatile uint32_t*) (DMA1_BASE+0x10+0x18*5))
#define DMA1_S5NDTR     *((volatile uint32_t*) (DMA1_BASE+0x14+0x18*5))
#define DMA1_S5PAR      *((volatile uint32_t*) (DMA1_BASE+0x18+0x18*5))
#define DMA1_S5M0AR     *((volatile uint32_t*) (DMA1_BASE+0x1C+0x18*5))
#define DMA1_S5M1AR     *((volatile uint32_t*) (DMA1_BASE+0x20+0x18*5))
#define DMA1_S5FCR      *((volatile uint32_t*) (DMA1_BASE+0x24+0x24*5))

#define DMA1_S1CR       *((volatile uint32_t*) (DMA1_BASE+0x10+0x18*1))
#define DMA1_S1NDTR     *((volatile uint32_t*) (DMA1_BASE+0x14+0x18*1))
#define DMA1_S1PAR      *((volatile uint32_t*) (DMA1_BASE+0x18+0x18*1))
#define DMA1_S1M0AR     *((volatile uint32_t*) (DMA1_BASE+0x1C+0x18*1))
#define DMA1_S1M1AR     *((volatile uint32_t*) (DMA1_BASE+0x20+0x18*1))
#define DMA1_S1FCR      *((volatile uint32_t*) (DMA1_BASE+0x24+0x24*1))

#define DMA1_S6CR       *((volatile uint32_t*) (DMA1_BASE+0x10+0x18*6))
#define DMA1_S6NDTR     *((volatile uint32_t*) (DMA1_BASE+0x14+0x18*6))
#define DMA1_S6PAR      *((volatile uint32_t*) (DMA1_BASE+0x18+0x18*6))
#define DMA1_S6M0AR     *((volatile uint32_t*) (DMA1_BASE+0x1C+0x18*6))
#define DMA1_S6M1AR     *((volatile uint32_t*) (DMA1_BASE+0x20+0x18*6))
#define DMA1_S6FCR      *((volatile uint32_t*) (DMA1_BASE+0x24+0x24*6))

#define DMA1_S7CR       *((volatile uint32_t*) (DMA1_BASE+0x10+0x18*7))
#define DMA1_S7NDTR     *((volatile uint32_t*) (DMA1_BASE+0x14+0x18*7))
#define DMA1_S7PAR      *((volatile uint32_t*) (DMA1_BASE+0x18+0x18*7))
#define DMA1_S7M0AR     *((volatile uint32_t*) (DMA1_BASE+0x1C+0x18*7))
#define DMA1_S7M1AR     *((volatile uint32_t*) (DMA1_BASE+0x20+0x18*7))
#define DMA1_S7FCR      *((volatile uint32_t*) (DMA1_BASE+0x24+0x24*7))

#define DMA1_S0CR       *((volatile uint32_t*) (DMA1_BASE+0x10+0x18*0))
#define DMA1_S0NDTR     *((volatile uint32_t*) (DMA1_BASE+0x14+0x18*0))
#define DMA1_S0PAR      *((volatile uint32_t*) (DMA1_BASE+0x18+0x18*0))
#define DMA1_S0M0AR     *((volatile uint32_t*) (DMA1_BASE+0x1C+0x18*0))
#define DMA1_S0M1AR     *((volatile uint32_t*) (DMA1_BASE+0x20+0x18*0))
#define DMA1_S0FCR      *((volatile uint32_t*) (DMA1_BASE+0x24+0x24*0))

#define DMA1_S2CR       *((volatile uint32_t*) (DMA1_BASE+0x10+0x18*2))
#define DMA1_S2NDTR     *((volatile uint32_t*) (DMA1_BASE+0x14+0x18*2))
#define DMA1_S2PAR      *((volatile uint32_t*) (DMA1_BASE+0x18+0x18*2))
#define DMA1_S2M0AR     *((volatile uint32_t*) (DMA1_BASE+0x1C+0x18*2))
#define DMA1_S2M1AR     *((volatile uint32_t*) (DMA1_BASE+0x20+0x18*2))
#define DMA1_S2FCR      *((volatile uint32_t*) (DMA1_BASE+0x24+0x24*2))

#define DMA1_S4CR       *((volatile uint32_t*) (DMA1_BASE+0x10+0x18*4))
#define DMA1_S4NDTR     *((volatile uint32_t*) (DMA1_BASE+0x14+0x18*4))
#define DMA1_S4PAR      *((volatile uint32_t*) (DMA1_BASE+0x18+0x18*4))
#define DMA1_S4M0AR     *((volatile uint32_t*) (DMA1_BASE+0x1C+0x18*4))
#define DMA1_S4M1AR     *((volatile uint32_t*) (DMA1_BASE+0x20+0x18*4))
#define DMA1_S4FCR      *((volatile uint32_t*) (DMA1_BASE+0x24+0x24*4))

//SYSTICK
#define SYSTICK_CTRL    *((volatile uint32_t*) (SYSTICK_BASE+0x00))
#define SYSTICK_LOAD    *((volatile uint32_t*) (SYSTICK_BASE+0x04))
#define SYSTICK_VAL     *((volatile uint32_t*) (SYSTICK_BASE+0x08))
#define SYSTICK_CALIB   *((volatile uint32_t*) (SYSTICK_BASE+0x0C))

//USART1
#define USART1_SR        *((volatile uint32_t*) (USART1_BASE+0x00))
#define USART1_DR        *((volatile uint32_t*) (USART1_BASE+0x04))
#define USART1_BRR       *((volatile uint32_t*) (USART1_BASE+0x08))
#define USART1_CR1       *((volatile uint32_t*) (USART1_BASE+0x0C))
#define USART1_CR2       *((volatile uint32_t*) (USART1_BASE+0x10))
#define USART1_CR3       *((volatile uint32_t*) (USART1_BASE+0x14))
#define USART1_GTPR      *((volatile uint32_t*) (USART1_BASE+0x18))

//USART6
#define USART6_SR        *((volatile uint32_t*) (USART6_BASE+0x00))
#define USART6_DR        *((volatile uint32_t*) (USART6_BASE+0x04))
#define USART6_BRR       *((volatile uint32_t*) (USART6_BASE+0x08))
#define USART6_CR1       *((volatile uint32_t*) (USART6_BASE+0x0C))
#define USART6_CR2       *((volatile uint32_t*) (USART6_BASE+0x10))
#define USART6_CR3       *((volatile uint32_t*) (USART6_BASE+0x14))
#define USART6_GTPR      *((volatile uint32_t*) (USART6_BASE+0x18))

//I2C1
#define I2C1_CR1         *((volatile uint32_t*) (I2C1_BASE+0x00))
#define I2C1_CR2         *((volatile uint32_t*) (I2C1_BASE+0x04))
#define I2C1_OAR1        *((volatile uint32_t*) (I2C1_BASE+0x08))
#define I2C1_OAR2        *((volatile uint32_t*) (I2C1_BASE+0x0C))
#define I2C1_DR          *((volatile uint32_t*) (I2C1_BASE+0x10))
#define I2C1_SR1         *((volatile uint32_t*) (I2C1_BASE+0x14))
#define I2C1_SR2         *((volatile uint32_t*) (I2C1_BASE+0x18))
#define I2C1_CCR         *((volatile uint32_t*) (I2C1_BASE+0x1C))
#define I2C1_TRISE       *((volatile uint32_t*) (I2C1_BASE+0x20))
#define I2C1_FLTR        *((volatile uint32_t*) (I2C1_BASE+0x24))
#define I2C_CR2_FRQ_MASK 0xFFC0
#define I2C_CCR_MASK     0xFFF

//SPI1
#define SPI1_CR1         *((volatile uint32_t*) (SPI1_BASE+0x00))
#define SPI1_CR2         *((volatile uint32_t*) (SPI1_BASE+0x04))
#define SPI1_SR          *((volatile uint32_t*) (SPI1_BASE+0x08))
#define SPI1_DR          *((volatile uint32_t*) (SPI1_BASE+0x0C))
#define SPI1_CR1         *((volatile uint32_t*) (SPI1_BASE+0x00))

//TIM3
#define TIM3_CR1         *((volatile uint32_t*) (TIM3_BASE+0x00))
#define TIM3_CCMR1       *((volatile uint32_t*) (TIM3_BASE+0x18))
#define TIM3_CCMR2       *((volatile uint32_t*) (TIM3_BASE+0x1C))
#define TIM3_CCR1        *((volatile uint32_t*) (TIM3_BASE+0x34))
#define TIM3_CCER        *((volatile uint32_t*) (TIM3_BASE+0x20))
#define TIM3_CNT         *((volatile uint32_t*) (TIM3_BASE+0x24))
#define TIM3_PSC         *((volatile uint32_t*) (TIM3_BASE+0x28))
#define TIM3_ARR         *((volatile uint32_t*) (TIM3_BASE+0x2C))


//TIM2
#define TIM2_CR1         *((volatile uint32_t*) (TIM2_BASE+0x00))
#define TIM2_CR2         *((volatile uint32_t*) (TIM2_BASE+0x04))
#define TIM2_SR          *((volatile uint32_t*) (TIM2_BASE+0x10))
#define TIM2_CCMR1       *((volatile uint32_t*) (TIM2_BASE+0x18))
#define TIM2_CCMR2       *((volatile uint32_t*) (TIM2_BASE+0x1C))
#define TIM2_CCR1        *((volatile uint32_t*) (TIM2_BASE+0x34))
#define TIM2_CCR2        *((volatile uint32_t*) (TIM2_BASE+0x38))
#define TIM2_CCR3        *((volatile uint32_t*) (TIM2_BASE+0x3C))
#define TIM2_CCR4        *((volatile uint32_t*) (TIM2_BASE+0x40))
#define TIM2_CCER        *((volatile uint32_t*) (TIM2_BASE+0x20))
#define TIM2_CNT         *((volatile uint32_t*) (TIM2_BASE+0x24))
#define TIM2_PSC         *((volatile uint32_t*) (TIM2_BASE+0x28))
#define TIM2_ARR         *((volatile uint32_t*) (TIM2_BASE+0x2C))
#define TIM2_DIER        *((volatile uint32_t*) (TIM2_BASE+0x0C))
#define TIM2_EGR         *((volatile uint32_t*) (TIM2_BASE+0x14))


//TIM5
#define TIM5_CR1         *((volatile uint32_t*) (TIM5_BASE+0x00))
#define TIM5_CR2         *((volatile uint32_t*) (TIM5_BASE+0x04))
#define TIM5_SR          *((volatile uint32_t*) (TIM5_BASE+0x10))
#define TIM5_CCMR1       *((volatile uint32_t*) (TIM5_BASE+0x18))
#define TIM5_CCMR2       *((volatile uint32_t*) (TIM5_BASE+0x1C))
#define TIM5_CCR1        *((volatile uint32_t*) (TIM5_BASE+0x34))
#define TIM5_CCR2        *((volatile uint32_t*) (TIM5_BASE+0x38))
#define TIM5_CCR3        *((volatile uint32_t*) (TIM5_BASE+0x3C))
#define TIM5_CCR4        *((volatile uint32_t*) (TIM5_BASE+0x40))
#define TIM5_CCER        *((volatile uint32_t*) (TIM5_BASE+0x20))
#define TIM5_CNT         *((volatile uint32_t*) (TIM5_BASE+0x24))
#define TIM5_PSC         *((volatile uint32_t*) (TIM5_BASE+0x28))
#define TIM5_ARR         *((volatile uint32_t*) (TIM5_BASE+0x2C))
#define TIM5_DIER        *((volatile uint32_t*) (TIM5_BASE+0x0C))
#define TIM5_EGR         *((volatile uint32_t*) (TIM5_BASE+0x14))



/* GPIO B */
#define GPIOB_MODER     *((volatile uint32_t*) (GPIOB_BASE+0x00))
#define GPIOB_OTYPER    *((volatile uint32_t*) (GPIOB_BASE+0x04))
#define GPIOB_BSRR      *((volatile uint32_t*) (GPIOB_BASE+0x18))
#define GPIOB_AFRL      *((volatile uint32_t*) (GPIOB_BASE+0x20))
#define GPIOB_AFRH      *((volatile uint32_t*) (GPIOB_BASE+0x24))

#define GPIOA_MODER     *((volatile uint32_t*) (GPIOA_BASE+0x00))
#define GPIOA_AFRL      *((volatile uint32_t*) (GPIOA_BASE+0x20))
#define GPIOA_AFRH      *((volatile uint32_t*) (GPIOA_BASE+0x24))
#define GPIOA_OSPEEDR   *((volatile uint32_t*) (GPIOA_BASE+0x08))
#define GPIOA_BSRR      *((volatile uint32_t*) (GPIOA_BASE+0x18))
#define GPIOA_PUPDR     *((volatile uint32_t*) (GPIOA_BASE+0x0C))
#define GPIOA_OTYPER    *((volatile uint32_t*) (GPIOA_BASE+0x04))

#endif