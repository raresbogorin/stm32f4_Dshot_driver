#ifndef SPI
#define SPI

#include "hal.h"
#include <stdint.h>

void spi1_setup(void);
void chip_select(void);
void chip_release(void);
void spi1_write(uint8_t*, uint32_t, uint8_t);
void spi1_read(uint8_t*, uint32_t, uint8_t);
void spi1_read2(uint8_t* data, uint32_t len, uint8_t addr);
void spi1_write16(uint8_t*, uint32_t, uint8_t);
void spi1_read16(uint8_t*, uint32_t, uint8_t);
void spi1_write_byte(uint8_t byte);
uint16_t spi1_read_byte(void);
void spi1_write_bytes(uint8_t*, uint32_t);

#endif