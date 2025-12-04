#include "dshot.h"
#include "nvic.h"
#include "hal.h"
#include "ssd1306.h"


static uint16_t dshot_packet_m1;
static uint16_t dshot_packet_m2;
static uint16_t dshot_packet_m3;
static uint16_t dshot_packet_m4;

// static uint32_t dshot_buffer_m1[17];
// static uint32_t dshot_buffer_m2[17];
// static uint32_t dshot_buffer_m3[17];
// static uint32_t dshot_buffer_m4[17];

static uint32_t dshot_buffer_m1[30];
static uint32_t dshot_buffer_m2[30];
static uint32_t dshot_buffer_m3[30];
static uint32_t dshot_buffer_m4[30];

// volatile uint8_t transfer_state_m1 = READY;
// volatile uint8_t transfer_state_m2 = READY;
// volatile uint8_t transfer_state_m3 = READY;
// volatile uint8_t transfer_state_m4 = READY;

volatile uint8_t transfer_state_m1 = TC;
volatile uint8_t transfer_state_m2 = TC;
volatile uint8_t transfer_state_m3 = TC;
volatile uint8_t transfer_state_m4 = TC;
// volatile uint8_t transfer_state = TC;

void tim2_setup(void)
{
    //PA0 as timer output ch1
    RCC_APB1ENR |= (1<<0);
    RCC_AHB1ENR |= (1<<0);

    //pin A0 stream 5
    GPIOA_MODER |= (2<<0);
    GPIOA_AFRL |= (1<<0);
    GPIOA_OSPEEDR |= (3<<0);

    //pin A1
    GPIOA_MODER |= (2<<2);
    GPIOA_AFRL |= (1<<4);
    GPIOA_OSPEEDR |= (3<<2);

    //pin A2
    GPIOA_MODER |= (2<<4);
    GPIOA_AFRL |= (1<<8);
    GPIOA_OSPEEDR |= (3<<4);

    //pin A3
    GPIOA_MODER |= (2<<6);
    GPIOA_AFRL |= (1<<12);
    GPIOA_OSPEEDR |= (3<<6);


    //dma settings
    TIM2_CR2 |= (1<<3);

    TIM2_DIER |= (1<<9);
    TIM2_DIER |= (1<<10);
    TIM2_DIER |= (1<<11);
    TIM2_DIER |= (1<<12);
    TIM2_DIER |= (1<<1);
    
    TIM2_DIER |= (1<<0);

    //ch1
    TIM2_CCMR1 |= (6<<4);
    TIM2_CCMR1 |= (0<<0);
    //ch2
    TIM2_CCMR1 |= (6<<12);
    TIM2_CCMR1 |= (0<<8);
    //ch3
    TIM2_CCMR2 |= (6<<4);
    TIM2_CCMR2 |= (0<<0);
    //ch4
    TIM2_CCMR2 |= (6<<12);
    TIM2_CCMR2 |= (0<<8);

    //ccr preload
    TIM2_CCMR1 |= (1<<3);
    TIM2_CCMR1 |= (1<<11);
    TIM2_CCMR2 |= (1<<3);
    TIM2_CCMR2 |= (1<<11);

    //capture/compare enable
    TIM2_CCER |= (1<<0);
    TIM2_CCER |= (1<<4);
    // TIM2_CCER |= (1<<8);
    // TIM2_CCER |= (1<<12);
    
    TIM2_ARR = DSHOT_PERIOD;
	TIM2_CCR1 = 0;
    TIM2_CCR2 = 0;
    TIM2_CCR3 = 0;
    TIM2_CCR4 = 0;
    
    nvic_irq_enable(28);

    // TIM2_CR1 |= (1<<2);

    // TIM2_CR1 |= (1<<0);    
}
void tim5_setup(void)
{
    //PA0 as timer output ch1
    RCC_APB1ENR |= (1<<3);
    RCC_AHB1ENR |= (1<<0);

    //pin A0
    GPIOA_MODER |= (2<<0);
    GPIOA_AFRL |= (2<<0);
    GPIOA_OSPEEDR |= (3<<0);

    //pin A1
    GPIOA_MODER |= (2<<2);
    GPIOA_AFRL |= (2<<4);
    GPIOA_OSPEEDR |= (3<<2);

    //pin A2
    GPIOA_MODER |= (2<<4);
    GPIOA_AFRL |= (2<<8);
    GPIOA_OSPEEDR |= (3<<4);

    //pin A3
    GPIOA_MODER |= (2<<6);
    GPIOA_AFRL |= (2<<12);
    GPIOA_OSPEEDR |= (3<<6);


    //dma settings
    TIM5_CR2 |= (1<<3);

    TIM5_DIER |= (1<<9);
    TIM5_DIER |= (1<<10);
    TIM5_DIER |= (1<<11);
    TIM5_DIER |= (1<<12);

    //ch1
    TIM5_CCMR1 |= (6<<4);
    TIM5_CCMR1 |= (0<<0);
    //ch2
    TIM5_CCMR1 |= (6<<12);
    TIM5_CCMR1 |= (0<<8);
    //ch3
    TIM5_CCMR2 |= (6<<4);
    TIM5_CCMR2 |= (0<<0);
    //ch4
    TIM5_CCMR2 |= (6<<12);
    TIM5_CCMR2 |= (0<<8);

    //ccr preload
    TIM5_CCMR1 |= (1<<3);
    TIM5_CCMR1 |= (1<<11);
    TIM5_CCMR2 |= (1<<3);
    TIM5_CCMR2 |= (1<<11);

    //capture/compare enable
    TIM5_CCER |= (1<<0);
    TIM5_CCER |= (1<<4);
    TIM5_CCER |= (1<<8);
    TIM5_CCER |= (1<<12);
    
    TIM5_ARR = DSHOT_PERIOD;
    TIM5_CCR1 = 0;
    TIM5_CCR2 = 0;
    TIM5_CCR3 = 0;
    TIM5_CCR4 = 0;
    
    nvic_irq_enable(50);

    TIM5_CR1 |= (1<<0);
}

void dma1_setup(void)
{
	RCC_AHB1ENR |= (1<<21);

	//stream 5 setup CH1 timer
    DMA1_S5CR = 0;
	while(DMA1_S5CR & 1);

	DMA1_S5CR |= (3<<25);
	DMA1_S5CR |= (1<<10);
	DMA1_S5CR |= (2<<13);
	DMA1_S5CR |= (2<<11);
	DMA1_S5CR |= (1<<6);
	DMA1_S5CR |= (1<<4);
	// DMA1_S5CR |= (1<<8);

	// DMA1_S5NDTR |= 17;
    // DMA1_S5PAR |= (uint32_t)(&TIM2_CCR1);
    // DMA1_S5M0AR |= (uint32_t)(&dshot_buffer_m2);

    //stream 1 setup CH3 timer
    DMA1_S1CR = 0;
    while(DMA1_S1CR & 1);

    DMA1_S1CR |= (3<<25);
    DMA1_S1CR |= (1<<10);
    DMA1_S1CR |= (2<<13);
    DMA1_S1CR |= (2<<11);
    DMA1_S1CR |= (1<<6);
    DMA1_S1CR |= (1<<4);
    // DMA1_S5CR |= (1<<8);

    // DMA1_S1NDTR |= 17;
    // DMA1_S1PAR |= (uint32_t)(&TIM2_CCR3);
    // DMA1_S1M0AR |= (uint32_t)(&dshot_buffer);

    //stream 6 setup CH2 timer
    DMA1_S6CR = 0;
    while(DMA1_S6CR & 1);

    DMA1_S6CR |= (3<<25);
    DMA1_S6CR |= (1<<10);
    DMA1_S6CR |= (2<<13);
    DMA1_S6CR |= (2<<11);
    DMA1_S6CR |= (1<<6);
    DMA1_S6CR |= (1<<4);
    // DMA1_S5CR |= (1<<8);

    // DMA1_S6NDTR |= 17;
    // DMA1_S6PAR |= (uint32_t)(&TIM2_CCR2);
    // DMA1_S6M0AR |= (uint32_t)(&dshot_buffer);

    //stream 7 setup CH4 timer
    DMA1_S7CR = 0;
    while(DMA1_S7CR & 1);

    DMA1_S7CR |= (3<<25);
    DMA1_S7CR |= (1<<10);
    DMA1_S7CR |= (2<<13);
    DMA1_S7CR |= (2<<11);
    DMA1_S7CR |= (1<<6);
    DMA1_S7CR |= (1<<4);
    // DMA1_S5CR |= (1<<8);

    // DMA1_S6NDTR |= 17;
    // DMA1_S6PAR |= (uint32_t)(&TIM2_CCR2);
    // DMA1_S6M0AR |= (uint32_t)(&dshot_buffer);



	nvic_irq_enable(16);
    // nvic_irq_enable(12);
    nvic_irq_enable(17);
    // nvic_irq_enable(47);

}
void dma1_setup_tim5(void)
{
    RCC_AHB1ENR |= (1<<21);

    //stream 2 setup CH1 timer
    DMA1_S2CR = 0;
    while(DMA1_S2CR & 1);

    DMA1_S2CR |= (6<<25);
    DMA1_S2CR |= (1<<10);
    DMA1_S2CR |= (2<<13);
    DMA1_S2CR |= (2<<11);
    DMA1_S2CR |= (1<<6);
    DMA1_S2CR |= (1<<4);

    //stream 4 setup CH2 timer
    DMA1_S4CR = 0;
    while(DMA1_S4CR & 1);

    DMA1_S4CR |= (6<<25);
    DMA1_S4CR |= (1<<10);
    DMA1_S4CR |= (2<<13);
    DMA1_S4CR |= (2<<11);
    DMA1_S4CR |= (1<<6);
    DMA1_S4CR |= (1<<4);

    //stream 0 setup CH3 timer
    DMA1_S0CR = 0;
    while(DMA1_S0CR & 1);

    DMA1_S0CR |= (6<<25);
    DMA1_S0CR |= (1<<10);
    DMA1_S0CR |= (2<<13);
    DMA1_S0CR |= (2<<11);
    DMA1_S0CR |= (1<<6);
    DMA1_S0CR |= (1<<4);

    //stream 1 setup CH4 timer
    DMA1_S1CR = 0;
    while(DMA1_S1CR & 1);

    DMA1_S1CR |= (6<<25);
    DMA1_S1CR |= (1<<10);
    DMA1_S1CR |= (2<<13);
    DMA1_S1CR |= (2<<11);
    DMA1_S1CR |= (1<<6);
    DMA1_S1CR |= (1<<4);



    // nvic_irq_enable(16);
    // nvic_irq_enable(12);
    // nvic_irq_enable(17);
    // nvic_irq_enable(47);

    nvic_irq_enable(11);
    nvic_irq_enable(12);
    nvic_irq_enable(13);
    nvic_irq_enable(15);
}


void dshot_create_packet(uint16_t throttle, uint16_t* dshot_packet)
{
    uint16_t cmd = 48;
    *dshot_packet = 0;

    if(throttle>1999)
    {
        throttle = 1999;
    }

    // dshot_packet |= ((throttle + cmd)<<5);
    // dshot_packet |= (0<<4);

    *dshot_packet = ((throttle + cmd)<<1);


    // uint16_t value = dshot_packet;
    // uint16_t crc = (value ^ (value >> 4) ^ (value >> 8)) & 0x0F;

    uint16_t value = *dshot_packet;
    uint16_t crc = 0;

    int i = 0;

    for(; i<3; i++)
    {
        crc ^= value;
        value >>= 4;
    }

    crc &= 0x0F;

    *dshot_packet = ((*dshot_packet)<<4) | crc;

    // dshot_packet |= crc;
}

void dshot_create_buffer(uint32_t* dshot_buffer, uint16_t dshot_packet)
{
	int i = 0;

	dshot_buffer[16] = 0;
    dshot_buffer[17] = 0;
    dshot_buffer[18] = 0;
    dshot_buffer[19] = 0;
    dshot_buffer[20] = 0;
    dshot_buffer[21] = 0;
    dshot_buffer[22] = 0;
    dshot_buffer[23] = 0;
    dshot_buffer[24] = 0;
    dshot_buffer[25] = 0;
    dshot_buffer[26] = 0;
    dshot_buffer[27] = 0;
    dshot_buffer[28] = 0;
    dshot_buffer[29] = 0;
	
	for(; i<16; i++)
	{
		if(dshot_packet&(1<<15))
        {
        	dshot_buffer[i] = HIGH;
        }
        else
        {
        	dshot_buffer[i] = LOW;
        }
        dshot_packet = (dshot_packet<<1);
	}
}

void dshot_send_m2(uint16_t value)
{
	while(transfer_state_m2 != READY);

	dshot_create_packet(value, &dshot_packet_m2);
	dshot_create_buffer(dshot_buffer_m2, dshot_packet_m2);

    DMA1_S5NDTR |= 17;
    DMA1_S5PAR |= (uint32_t)(&TIM2_CCR1);
    DMA1_S5M0AR |= (uint32_t)(&dshot_buffer_m2);

    //TIM2_CNT = 0;
    TIM2_CCR1 = 0;

    DMA1_S5CR |= (1<<0);
    // TIM2_CNT = 0;
    TIM2_CR1 |= (1<<0);
    

    while(transfer_state_m2 != TC);

    transfer_state_m2 = READY;
}

void dshot_send_m1(uint16_t value)
{
    while(transfer_state_m1 != READY);

    dshot_create_packet(value, &dshot_packet_m1);
    dshot_create_buffer(dshot_buffer_m1, dshot_packet_m1);

    DMA1_S6NDTR |= 17;
    DMA1_S6PAR |= (uint32_t)(&TIM2_CCR2);
    DMA1_S6M0AR |= (uint32_t)(&dshot_buffer_m1);

    //TIM2_CNT = 0;
    TIM2_CCR2 = 0;

    DMA1_S6CR |= (1<<0);
    // TIM2_CNT = 0;
    TIM2_CR1 |= (1<<0);
    

    while(transfer_state_m1 != TC);

    transfer_state_m1 = READY;
}

void dshot_send_m3(uint16_t value)
{
    while(transfer_state_m3 != READY);

    dshot_create_packet(value, &dshot_packet_m3);
    dshot_create_buffer(dshot_buffer_m3, dshot_packet_m3);

    DMA1_S1NDTR |= 17;
    DMA1_S1PAR |= (uint32_t)(&TIM2_CCR3);
    DMA1_S1M0AR |= (uint32_t)(&dshot_buffer_m3);

    //TIM2_CNT = 0;
    TIM2_CCR3 = 0;

    DMA1_S1CR |= (1<<0);
    // TIM2_CNT = 0;
    TIM2_CR1 |= (1<<0);
    

    while(transfer_state_m3 != TC);

    transfer_state_m3 = READY;
}

void dshot_send_m4(uint16_t value)
{
    while(transfer_state_m4 != READY);

    dshot_create_packet(value, &dshot_packet_m4);
    dshot_create_buffer(dshot_buffer_m4, dshot_packet_m4);

    DMA1_S7NDTR |= 17;
    DMA1_S7PAR |= (uint32_t)(&TIM2_CCR4);
    DMA1_S7M0AR |= (uint32_t)(&dshot_buffer_m4);

    //TIM2_CNT = 0;
    TIM2_CCR4 = 0;

    DMA1_S7CR |= (1<<0);
    // TIM2_CNT = 0;
    TIM2_CR1 |= (1<<0);
    

    while(transfer_state_m4 != TC);

    transfer_state_m4 = READY;
}

void dshot_send2_m2(uint16_t value)
{
    while(transfer_state_m2 != TC);

    // dshot_create_packet(value, &dshot_packet_m2);
    // dshot_create_buffer(dshot_buffer_m2, dshot_packet_m2);
    // dshot_create_packet(value);
    // dshot_create_buffer();

    DMA1_S5NDTR |= 17;
    DMA1_S5PAR |= (uint32_t)(&TIM2_CCR1);
    DMA1_S5M0AR |= (uint32_t)(&dshot_buffer_m2);

    //TIM2_CNT = 0;
    TIM2_CCR1 = 0;


    transfer_state_m2 = READY;
    DMA1_S5CR |= (1<<0);
    // TIM2_CNT = 0;
    TIM2_CR1 |= (1<<0);
}
void dshot_send2_m1(uint16_t value)
{
    while(transfer_state_m1 != TC);

    DMA1_S6NDTR |= 17;
    DMA1_S6PAR |= (uint32_t)(&TIM2_CCR2);
    DMA1_S6M0AR |= (uint32_t)(&dshot_buffer_m1);

    TIM2_CCR2 = 0;

    transfer_state_m1 = READY;
    DMA1_S6CR |= (1<<0);
    TIM2_CR1 |= (1<<0);
}
void dshot_send2_m3(uint16_t value)
{
    while(transfer_state_m3 != TC);

    DMA1_S1NDTR |= 17;
    DMA1_S1PAR |= (uint32_t)(&TIM2_CCR3);
    DMA1_S1M0AR |= (uint32_t)(&dshot_buffer_m3);

    TIM2_CCR3 = 0;

    transfer_state_m3 = READY;
    DMA1_S1CR |= (1<<0);
    TIM2_CR1 |= (1<<0);
}
void dshot_send2_m4(uint16_t value)
{
    while(transfer_state_m4 != TC);

    DMA1_S7NDTR |= 17;
    DMA1_S7PAR |= (uint32_t)(&TIM2_CCR4);
    DMA1_S7M0AR |= (uint32_t)(&dshot_buffer_m4);

    TIM2_CCR4 = 0;

    transfer_state_m4 = READY;
    DMA1_S7CR |= (1<<0);
    TIM2_CR1 |= (1<<0);
}

void dshot_send_circ(uint16_t value)
{

	// dshot_create_packet(value);
	// dshot_create_buffer();

    TIM2_CNT = 0;
    TIM2_CCR1 = 0;

    DMA1_S5CR |= (1<<0);
    // TIM2_CNT = 0;
    TIM2_CR1 |= (1<<0);
}

void dshot_send2_m1_t5(uint16_t value)
{
    while(transfer_state_m1 != TC);

    DMA1_S2NDTR |= 30;
    DMA1_S2PAR |= (uint32_t)(&TIM5_CCR1);
    DMA1_S2M0AR |= (uint32_t)(&dshot_buffer_m1);

    TIM5_CCR1 = 0;

    transfer_state_m1 = READY;
    DMA1_S2CR |= (1<<0);
}
void dshot_send2_m2_t5(uint16_t value)
{
    while(transfer_state_m2 != TC);

    DMA1_S4NDTR |= 30;
    DMA1_S4PAR |= (uint32_t)(&TIM5_CCR2);
    DMA1_S4M0AR |= (uint32_t)(&dshot_buffer_m2);

    TIM5_CCR2 = 0;

    transfer_state_m2 = READY;
    DMA1_S4CR |= (1<<0);
}
void dshot_send2_m3_t5(uint16_t value)
{
    while(transfer_state_m3 != TC);

    DMA1_S0NDTR |= 30;
    DMA1_S0PAR |= (uint32_t)(&TIM5_CCR3);
    DMA1_S0M0AR |= (uint32_t)(&dshot_buffer_m3);

    TIM5_CCR3 = 0;

    transfer_state_m3 = READY;
    DMA1_S0CR |= (1<<0);
}
void dshot_send2_m4_t5(uint16_t value)
{
    while(transfer_state_m4 != TC);

    DMA1_S1NDTR |= 30;
    DMA1_S1PAR |= (uint32_t)(&TIM5_CCR4);
    DMA1_S1M0AR |= (uint32_t)(&dshot_buffer_m4);

    TIM5_CCR4 = 0;

    transfer_state_m4 = READY;
    DMA1_S1CR |= (1<<0);
}

void dshot_send(uint16_t v1, uint16_t v2, uint16_t v3, uint16_t v4)
{
    dshot_create_packet(v1, &dshot_packet_m1);
    dshot_create_buffer(dshot_buffer_m1, dshot_packet_m1);

    dshot_create_packet(v2, &dshot_packet_m2);
    dshot_create_buffer(dshot_buffer_m2, dshot_packet_m2);

    dshot_create_packet(v4, &dshot_packet_m3);
    dshot_create_buffer(dshot_buffer_m3, dshot_packet_m3);

    dshot_create_packet(v3, &dshot_packet_m4);
    dshot_create_buffer(dshot_buffer_m4, dshot_packet_m4);
    
    dshot_send2_m1_t5(v1);
    dshot_send2_m2_t5(v2);
    dshot_send2_m3_t5(v3);
    dshot_send2_m4_t5(v4);
}

void adc_setup(void)
{
	//pin PA3
	RCC_APB2ENR |= (1<<8);
	RCC_AHB1ENR |= (1<<0);
	GPIOA_MODER |= (3<<8);

	uint32_t val = ADC_SMPR2;

	val = (7<<12);

	ADC_SMPR2 = val;
	ADC_SQR3 |= (4<<0);


	// ADC_CR1 |= (1<<24);
	ADC_CR2 |= (1<<0);
}

int adc_read(void)
{
	ADC_CR2 |= (1<<30);
	while(ADC_CR2 & (1<<30));
	while(!(ADC_SR & (1<<1)));

	return (int)(ADC_DR);
}