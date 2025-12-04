CC = arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
CFLAGS = -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=vfpv4 -std=gnu11 -nostdlib -Wall
LDFLAGS = -T linker.ld

LINKER_SCRIPT := linker.ld

SOURCES = main.c i2c.c USART.c ssd1306.c fonts.c vector.c pwm.c dshot.c nvic.c system.c SPI.c MPU6050.c st7789.c fonts7789.c
OBJECTS = $(SOURCES:.c=.o)
OUTPUT := main.elf
BINARY := main.bin

#del /Q *.o

all:
	$(CC) -c $(CFLAGS) $(SOURCES)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJECTS) -o $(OUTPUT)
	$(OBJCOPY) -O binary $(OUTPUT) $(BINARY)