#include "i2c.h"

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

    //100kHz
    I2C1_CCR &= ~(I2C_CCR_MASK);
    //I2C1_CCR |= (0<<15) | (0<<14) | (250<<0);
    I2C1_CCR |= (0<<15) | (0<<14) | (125<<0);

    I2C1_TRISE &= ~(63);
    // I2C1_TRISE |= (51<<0);
    I2C1_TRISE |= (26<<0);

    // //400kHz
    // I2C1_CCR &= ~(I2C_CCR_MASK);
    // I2C1_CCR |= (0<<15) | (0<<14) | (62<<0);

    // I2C1_TRISE &= ~(63);
    // I2C1_TRISE |= (12<<0);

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

void i2c1_read_data_adress(uint8_t* byte, uint32_t length, uint32_t register_adress, uint8_t slave_adress)
{
    volatile uint32_t reg = 0;

    //while(I2C1_SR2 & (1<<1));

    I2C1_CR1 |= (1<<10);
    I2C1_CR1 &= ~(1<<11);

    i2c1_send_start();

    //send slave adress
    reg = I2C1_SR1;
    I2C1_DR = (slave_adress);
    //while((I2C1_SR2 & ((1<<1) | (1<<0))) != ((1<<1) | (1<<0)));
    while(!(I2C1_SR1 & (1<<1)));
    if(length == 1)
    {
        I2C1_CR1 &= ~(1<<10);
    }
    
    reg = I2C1_SR1;
    reg = I2C1_SR2;

    //send register adress
    while(!(I2C1_SR1 & (1<<7)));
    I2C1_DR = register_adress;
    while(!(I2C1_SR1 & (1<<2)));

    i2c1_send_start();

    I2C1_DR = (slave_adress|1);
    //while((I2C1_SR2 & ((1<<1) | (1<<0))) != ((1<<1) | (1<<0)));
    while(!(I2C1_SR1 & (1<<1)));
    
    reg = I2C1_SR1;
    reg = I2C1_SR2;

    //send byte
    //wait for availability
    int i = 0;
    for(; i < length-2; i++)
    {
        while(!(I2C1_SR1 & (1<<6)));
        byte[i] = I2C1_DR;
        while(!(I2C1_SR1 & (1<<2)));
    }
    I2C1_CR1 &= ~(1<<10);
    i2c1_send_stop();
    while(!(I2C1_SR1 & (1<<6)));
    byte[i++] = I2C1_DR;
    while(!(I2C1_SR1 & (1<<2)));
    while(!(I2C1_SR1 & (1<<6)));
    byte[i++] = I2C1_DR;
    // while(!(I2C1_SR1 & (1<<2)));
    i2c1_send_stop();
}