#include <stdint.h>
#include "ssd1306.h"
// #include <math.h>


extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _lddata;
extern uint32_t _sbss;
extern uint32_t _ebss;

#define CLOCK_SPEED 100000000



const uint32_t DELAY_MAX = 0x0000BEEF*8;

/* Global Uninitialized varible */
volatile uint32_t delay_counter;

void delay() {
    for(delay_counter=DELAY_MAX/8192; delay_counter--;);
}

/* Clock */

#define RCC_BASE   0x40023800
#define SYSTICK_BASE 0xE000E010
#define USART1_BASE 0x40011000
#define USART6_BASE 0x40011400
#define I2C1_BASE  0x40005400
#define GPIOB_BASE 0x40020400
#define GPIOA_BASE 0x40020000
#define GPIOC_BASE 0x40020800
#define FLASH_BASE 0x40023C00
#define TIM3_BASE  0x40000400
#define PWR_BASE   0x40007000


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

//TIM3
#define TIM3_CR1         *((volatile uint32_t*) (TIM3_BASE+0x00))
#define TIM3_CCMR1       *((volatile uint32_t*) (TIM3_BASE+0x18))
#define TIM3_CCMR2       *((volatile uint32_t*) (TIM3_BASE+0x1C))
#define TIM3_CCR1        *((volatile uint32_t*) (TIM3_BASE+0x34))
#define TIM3_CCER        *((volatile uint32_t*) (TIM3_BASE+0x20))
#define TIM3_CNT         *((volatile uint32_t*) (TIM3_BASE+0x24))
#define TIM3_PSC         *((volatile uint32_t*) (TIM3_BASE+0x28))
#define TIM3_ARR         *((volatile uint32_t*) (TIM3_BASE+0x2C))



/* GPIO B */
#define GPIOB_MODER     *((volatile uint32_t*) (GPIOB_BASE+0x00))
#define GPIOB_OTYPER    *((volatile uint32_t*) (GPIOB_BASE+0x04))
#define GPIOB_BSRR      *((volatile uint32_t*) (GPIOB_BASE+0x18))
#define GPIOB_AFRL      *((volatile uint32_t*) (GPIOB_BASE+0x20))
#define GPIOB_AFRH      *((volatile uint32_t*) (GPIOB_BASE+0x24))

#define GPIOA_MODER     *((volatile uint32_t*) (GPIOA_BASE+0x00))
#define GPIOA_AFRL      *((volatile uint32_t*) (GPIOA_BASE+0x20))
#define GPIOA_AFRH      *((volatile uint32_t*) (GPIOA_BASE+0x24))



/* Global initialized variable */
uint32_t isLoop = 1;
volatile uint32_t counter = 0;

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

void pwm_setup(void);
void usart1_setup(uint32_t);
void usart1_write(const char*);
void usart6_write(char*);
void usart1_write_char(char ch);
void usart6_write_char(char ch);
void usart6_write_int(uint32_t);

void i2c1_pins_setup(void);
void i2c1_setup(void);
void i2c1_send_start(void);
void i2c1_send_stop(void);
void i2c1_write_byte(uint8_t*, uint8_t);
void i2c1_write_data(uint8_t*, uint32_t, uint8_t);
void i2c1_write_data_adress(uint8_t*, uint32_t, uint32_t, uint8_t);


int main(void)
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


    //enable clock on GPIOB
    RCC_AHB1ENR |= (1 << 1);


    systick_setup();
    pwm_setup();
    usart1_setup(115200);

    // //test with led
    // GPIOB_MODER &= ~(1 << 3);
    // GPIOB_MODER |=  (1 << 2);
    // GPIOB_BSRR |= (1 << 1);
    // delay_ms(250);
    // GPIOB_BSRR |= (1 << (1+16));
    // delay_ms(250);

    i2c1_setup();
    
    ssd1306_Init();
    SSD1306_COLOR color = White;
    ssd1306_SetCursor(20, 20);
    ssd1306_WriteString("Salut", Font_7x10, color);
    ssd1306_UpdateScreen();

   
    //usart1_write("Hello!");

    /* set PA5 to output mode */
    GPIOB_MODER &= ~(1 << 3);
    GPIOB_MODER |=  (1 << 2);
    


    while(isLoop)
    {
        /* set HIGH on PA5 */
        // GPIOB_BSRR |= (1 << 1);
        // delay();

        // /* set LOW on PA5 */
        // GPIOB_BSRR |= (1 << (1+16));
        // delay();

        for(int i=0; i<= 65535; i++)
        {
            TIM3_CCR1 = (i<<0);
            delay();
        }
        for(int i=65535; i>= 0; i--)
        {
            TIM3_CCR1 = (i<<0);
            delay();
        }
        ssd1306_WriteString(" x", Font_7x10, color);
        ssd1306_UpdateScreen();
        // usart6_write("HELLO!\n");
        // usart6_write_int(counter);
        // delay_ms(250);
    }

    return 0;
}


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

void usart1_setup(uint32_t bitrate)
{
    //enable rcc
    RCC_APB2ENR |= (1<<5);
    RCC_AHB1ENR |= (1<<0);

    //setup pins AF and clock on PA9-TX and PA10-RX
    GPIOA_MODER |= (2<<22);
    //GPIOA_MODER |= (2<<20);
    GPIOA_AFRH  |= (8<<12);
    //GPIOA_AFRH  |= (7<<8);

    USART6_CR1 |= (1<<3);
    USART6_CR1 &= ~(1<<10);
    USART6_CR1 &= ~(1<<12);
    USART6_CR2 &= ~(3<<12);
    //set rate
    USART6_BRR = ((54<<4) | (4<<0));

    //enable usart1
    USART6_CR1 |= (1<<13);
}


void usart1_write(const char* s)
{
    volatile uint32_t reg = USART1_SR;
    while(*s)
    {
        while(!(reg&(1<<6)))
        {
            reg = USART1_SR;
        }

        //USART1_DR &= ~(511);
        USART1_DR = (*s);
        s++;
    }
}
void usart6_write(char* s)
{
    while(*s)
    {
        while(!(USART6_SR & (1<<6)));
    
        USART6_DR = (char)(*s);

        s++;
    }

}

void usart1_write_char(char ch)
{
    volatile uint32_t reg = USART1_SR;
    
    while(!(reg&(1<<6)))
    {
        reg = USART1_SR;
    }

    //USART1_DR &= ~(511);
    USART1_DR = (char)ch;    
}
void usart6_write_char(char ch)
{
    volatile uint32_t reg = USART6_SR;
    
    while(!(reg&(1<<6)))
    {
        reg = USART6_SR;
    }

    USART6_DR = (char)ch;    
}
void usart6_write_int(uint32_t n)
{
    uint32_t temp = n;
    int div = 1;

    while(temp>0)
    {
        temp /= 10;
        div *= 10;
    } 
    div /= 10;

    while(div>0)
    {
        usart6_write_char('0'+(char)(n/div));
        n = n-((n/div)*div);
        div /= 10;
    }
    usart6_write_char('\n');
}

void i2c1_pins_setup(void)
{
    //Set PB6 and PB7 as AF and enable clocks
    RCC_AHB1ENR |= (1<<1);

    GPIOB_MODER &= ~(3<<12);
    GPIOB_MODER &= ~(3<<14);
    GPIOB_MODER |= (2<<12);
    GPIOB_MODER |= (2<<14);

    //set af mode
    GPIOB_AFRL &= ~(15<<24);
    GPIOB_AFRL &= ~(15<<28);
    GPIOB_AFRL |= (4<<24);
    GPIOB_AFRL |= (4<<28);

    GPIOB_OTYPER |= (3<<6);
}
void i2c1_setup(void)
{
    //enable clocks on i2c1
    i2c1_pins_setup();
    RCC_APB1ENR |= (1<<21);
    //RCC_APB1RSTR |= (1<<21);
    I2C1_CR1 = (1<<15);
    I2C1_CR1 = 0;
    //I2C1_CR1 &= ~(1<<0);

    //set speed in CR2
    I2C1_CR2 &= ~(I2C_CR2_FRQ_MASK);
    //I2C1_CR2 |= (50<<0);
    I2C1_CR2 |= (25<<0);

    I2C1_CCR &= ~(I2C_CCR_MASK);
    //I2C1_CCR |= (0<<15) | (0<<14) | (250<<0);
    I2C1_CCR |= (0<<15) | (0<<14) | (125<<0);

    I2C1_TRISE &= ~(63);
    // I2C1_TRISE |= (51<<0);
    I2C1_TRISE |= (26<<0);

    I2C1_CR1 |= (1<<0);
}
void i2c1_send_start(void)
{
    I2C1_CR1 |= (1<<8);
    while(!(I2C1_SR1 & (1<<0)));
}
void i2c1_send_stop(void)
{
    I2C1_CR1 |= (1<<9);
}
void i2c1_write_byte(uint8_t* byte, uint8_t slave_adress)
{
    uint32_t reg = 0;
    //clear ACK, STOP, ENABLE bits
    I2C1_CR1 &= ~((1<<0) | (1<<9) | (1<<10));
    I2C1_CR1 |= (1<<0);

    while(I2C1_SR2 & (1<<1));
    
    i2c1_send_start();

    //send slave adress
    I2C1_DR = (slave_adress<<1) | 0x00;
    while((I2C1_SR2 & ((1<<1) | (1<<0))) != ((1<<1) | (1<<0)));
    while(!(I2C1_SR1 & (1<<1)));
    reg = I2C1_SR1;
    reg = I2C1_SR2;

    //send byte
    //wait for availability
    while(!(I2C1_SR1 & (1<<7)));
    I2C1_DR = *byte;
    while(!(I2C1_SR1 & (1<<2)));

    i2c1_send_stop();

}
void i2c1_write_data(uint8_t* byte, uint32_t length, uint8_t slave_adress)
{
    //clear ACK, STOP, ENABLE bits
    I2C1_CR1 &= ~((1<<0) | (1<<9) | (1<<10));
    I2C1_CR1 |= (1<<0);

    while(I2C1_SR2 & (1<<1));

    i2c1_send_start();

    //send slave adress
    I2C1_DR = (slave_adress<<1) | 0x00;
    while((I2C1_SR2 & ((1<<1) | (1<<0))) != ((1<<1) | (1<<0)));
    while(!(I2C1_SR1 & (1<<1)));
    I2C1_SR1;
    I2C1_SR2;

    //send byte
    //wait for availability
    for(int i = 0; i < length; i++)
    {
        while(!(I2C1_SR1 & (1<<7)));
        I2C1_DR = byte[i];
        while(!(I2C1_SR1 & (1<<2)));
    }
    
    i2c1_send_stop();
}
void i2c1_write_data_adress(uint8_t* byte, uint32_t length, uint32_t register_adress, uint8_t slave_adress)
{
    volatile uint32_t reg = 0;
    //clear ACK, STOP, ENABLE bits
    // I2C1_CR1 &= ~((1<<0) | (1<<9) | (1<<10));
    // I2C1_CR1 |= (1<<0);

    //while(I2C1_SR2 & (1<<1));

    i2c1_send_start();

    //send slave adress
    I2C1_DR = (slave_adress);
    //while((I2C1_SR2 & ((1<<1) | (1<<0))) != ((1<<1) | (1<<0)));
    while(!(I2C1_SR1 & (1<<1)));

    reg = I2C1_SR1;
    reg = I2C1_SR2;

    //send register adress
    while(!(I2C1_SR1 & (1<<7)));
    I2C1_DR = register_adress;
    while(!(I2C1_SR1 & (1<<2)));

    //send byte
    //wait for availability
    for(int i = 0; i < length; i++)
    {
        while(!(I2C1_SR1 & (1<<7)));
        I2C1_DR = byte[i];
        while(!(I2C1_SR1 & (1<<2)));
    }
    
    i2c1_send_stop();
}

void Reset_Handler(void)
{
    // copy .data section from flash to ram
    uint32_t size = (uint32_t)&_edata - (uint32_t)&_sdata;
    uint8_t *pRAM = (uint8_t*)&_sdata;
    uint8_t *pFlash = (uint8_t*)&_lddata;

    for(int i=0; i<size; i++) {
        pRAM[i] = pFlash[i];
    }

    // initialize .bss section
    size = (uint32_t)&_ebss - (uint32_t)&_sbss;
    pRAM = (uint8_t*)&_sbss;

    for(int i=0; i<size; i++) {
        pRAM[i] = 0;
    }

    // call to main
    main();
}