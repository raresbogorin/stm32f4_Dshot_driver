#ifndef USART
#define USART

#include <stdint.h>
#include "hal.h"

void usart1_setup(uint32_t);
void usart1_write(const char*);
void usart6_write(char*);
void usart1_write_char(char ch);
void usart6_write_char(char ch);
void usart6_write_int(uint32_t);


#endif