#ifndef I2C
#define I2C

#include <stdint.h>
#include "hal.h"


void i2c1_pins_setup(void);
void i2c1_setup(void);
void i2c1_send_start(void);
void i2c1_send_stop(void);
void i2c1_write_byte(uint8_t*, uint8_t);
void i2c1_write_data(uint8_t*, uint32_t, uint8_t);
void i2c1_write_data_adress(uint8_t*, uint32_t, uint32_t, uint8_t);
void i2c1_read_data_adress(uint8_t* byte, uint32_t length, uint32_t register_adress, uint8_t slave_adress);

#endif