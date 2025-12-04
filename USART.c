#include "USART.h"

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