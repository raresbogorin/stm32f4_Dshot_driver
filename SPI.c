#include "SPI.h"

void spi1_setup(void)
{
	//enable clocks
	RCC_AHB1ENR |= (1<<0);
	RCC_APB2ENR |= (1<<12);

	//enable pins
	GPIOA_MODER |= (2<<10);
	GPIOA_MODER |= (2<<12);
	GPIOA_MODER |= (2<<14);

	//CS pin A8
	GPIOA_MODER |= (1<<16);
	GPIOA_BSRR |= (1<<8);
	// GPIOA_BSRR |= (1<<24);

	GPIOA_AFRL |= (5<<20);
	GPIOA_AFRL |= (5<<24);
	GPIOA_AFRL |= (5<<28);

	GPIOA_OSPEEDR |= (3<<10);
	GPIOA_OSPEEDR |= (3<<12);
	GPIOA_OSPEEDR |= (3<<14);

	//PULL pin HIGH

	//config
	SPI1_CR1 |= (1<<2);

	//speed
	// SPI1_CR1 |= (7<<3);
	SPI1_CR1 |= (0<<3);

	SPI1_CR1 |= (1<<1);
	// SPI1_CR1 |= (1<<0);

	//16 bit mode
	// SPI1_CR1 |= (1<<11);

	SPI1_CR2 |= (1<<2);


	//enable peripheral
	SPI1_CR1 |= (1<<6);
}

void chip_select(void)
{
	// GPIOA_BSRR |= (1<<8);
	GPIOA_BSRR |= (1<<24);
}

void chip_release(void)
{
	// GPIOA_BSRR |= (1<<24);
	GPIOA_BSRR |= (1<<8);
}

void spi1_write(uint8_t* data, uint32_t len, uint8_t addr)
{
	//CS LOW
	chip_select();

	while(SPI1_SR & (1<<7));
	SPI1_DR = addr;
	while(!(SPI1_SR & (1<<1)));

	//read register
	while(SPI1_SR & (1<<7));
	while(!(SPI1_SR & (1<<0)));
	data[0] = SPI1_DR;
	while(SPI1_SR & (1<<0));

	uint32_t i;
	for(i=0; i<len; i++)
	{
		while(SPI1_SR & (1<<7));
		SPI1_DR = data[i];
		while(!(SPI1_SR & (1<<1)));

		//read register
		while(SPI1_SR & (1<<7));
		while(!(SPI1_SR & (1<<0)));
		data[i] = SPI1_DR;
		while(SPI1_SR & (1<<0));
	}

	while(SPI1_SR & (1<<7));
	chip_release();
	//CS HIGH
}

void spi1_read(uint8_t* data, uint32_t len, uint8_t addr)
{
	//CS LOW
	chip_select();

	while(SPI1_SR & (1<<7));
	SPI1_DR = (addr|(1<<7));
	while(!(SPI1_SR & (1<<1)));

	//read register
	while(SPI1_SR & (1<<7));
	while(!(SPI1_SR & (1<<0)));
	data[0] = SPI1_DR;
	while(SPI1_SR & (1<<0));

	for(uint32_t i=0; i<len; i++)
	{
		while(SPI1_SR & (1<<7));
		while(!(SPI1_SR & (1<<0)));
		data[i] = SPI1_DR;
		while(SPI1_SR & (1<<0));
	}

	while(SPI1_SR & (1<<7));
	chip_release();
	//CS HIGH
}

void spi1_read2(uint8_t* data, uint32_t len, uint8_t addr)
{
	//CS LOW
	chip_select();

	for(uint32_t i=0; i<len; i++)
	{
		//send register to be read
		while(SPI1_SR & (1<<7));
		SPI1_DR = ((addr+i)|(1<<7));
		while(!(SPI1_SR & (1<<1)));

		//read register
		while(SPI1_SR & (1<<7));
		while(!(SPI1_SR & (1<<0)));
		data[i] = SPI1_DR;
		while(SPI1_SR & (1<<0));

		while(SPI1_SR & (1<<7));
		SPI1_DR = 0;
		while(!(SPI1_SR & (1<<1)));

		//read register
		while(SPI1_SR & (1<<7));
		while(!(SPI1_SR & (1<<0)));
		data[i] = SPI1_DR;
		while(SPI1_SR & (1<<0));
	}

	while(SPI1_SR & (1<<7));
	chip_release();
	//CS HIGH
}

void spi1_write16(uint8_t* data, uint32_t len, uint8_t addr)
{
	//CS LOW
	chip_select();

	while(SPI1_SR & (1<<7));
	SPI1_DR = ((addr<<8)|(data[0]));
	while(!(SPI1_SR & (1<<1)));

	//read register
	while(SPI1_SR & (1<<7));
	while(!(SPI1_SR & (1<<0)));
	data[0] = SPI1_DR;
	while(SPI1_SR & (1<<0));

	while(SPI1_SR & (1<<7));
	chip_release();
	//CS HIGH
}

void spi1_read16(uint8_t* data, uint32_t len, uint8_t addr)
{
	//CS LOW
	chip_select();

	for(uint32_t i=0; i<len; i++)
	{
		//send register to be read
		while(SPI1_SR & (1<<7));
		SPI1_DR = (((addr+i)|(1<<7))<<8);
		while(!(SPI1_SR & (1<<1)));

		//read register
		while(SPI1_SR & (1<<7));
		while(!(SPI1_SR & (1<<0)));
		data[i] = SPI1_DR;
		while(SPI1_SR & (1<<0));
	}

	while(SPI1_SR & (1<<7));
	chip_release();
	//CS HIGH
}

void spi1_write_byte(uint8_t byte)
{
	while(SPI1_SR & (1<<7));
	SPI1_DR = byte;
	while(!(SPI1_SR & (1<<1)));
	while(SPI1_SR & (1<<7));
}

uint16_t spi1_read_byte(void)
{
	uint16_t byte;
	while(!(SPI1_SR & (1<<0)));
	byte = SPI1_DR;

	return byte;
}

void spi1_write_bytes(uint8_t* data, uint32_t len)
{

	uint32_t i;
	for(i=0; i<len; i++)
	{
		while(SPI1_SR & (1<<7));
		SPI1_DR = data[i];
		while(!(SPI1_SR & (1<<1)));
	}

	while(SPI1_SR & (1<<7));
	//CS HIGH
}
