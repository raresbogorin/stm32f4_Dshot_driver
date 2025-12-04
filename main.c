#include <stdint.h>
#include "system.h"
#include "ssd1306.h"
#include "hal.h"
#include "i2c.h"
#include "USART.h"
#include "pwm.h"
#include "dshot.h"
#include "MPU6050.h"
#include "SPI.h"
#include "st7789.h"


extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _lddata;
extern uint32_t _sbss;
extern uint32_t _ebss;

#define CLOCK_SPEED 100000000




void arm(void)
{
    uint32_t time_now = getMs();
    while(getMs() < time_now+4000)
    {
        // dshot_send_m2(0);
        // dshot_send_m1(0);
        dshot_send(0, 0, 0, 0);
        // dshot_send2_m2(0);
        // dshot_send2_m1(0);
        // dshot_send2_m3(0);
        // dshot_send2_m4(0);
    }
}

extern Struct_MPU6050 MPU6050;




int main(void)
{
    system_setup();
    systick_setup();
    pwm_setup();
    usart1_setup(115200);
    i2c1_setup();
    adc_setup();
    tim5_setup();
    dma1_setup_tim5();
    spi1_setup();


    ssd1306_Init();
    SSD1306_COLOR color = White;
    ssd1306_SetCursor(0, 0);
    //ssd1306_WriteString("Salut", Font_7x10, color);
    ssd1306_UpdateScreen();


    // MPU6050_Initialization();
    ST7789_Init();
    ST7789_Test();


    // delay_ms(3000);
    // arm();


    // delay_ms(100);
    // chip_select();
    // spi1_write_byte(MPU6050_PWR_MGMT_1);
    // spi1_write_byte(1<<7);
    // chip_release();
    // delay_ms(100);

    // delay_ms(1000);
    // chip_select();
    // spi1_write_byte(0x6B);
    // spi1_write_byte(0);
    // chip_release();
    // delay_ms(100);
    


    while(1)
    {
        /* set HIGH on PA5 */
        // GPIOB_BSRR |= (1 << 1);
        // delay();

        // /* set LOW on PA5 */
        // GPIOB_BSRR |= (1 << (1+16));
        // delay();

        // for(int i=0; i<= 65535; i++)
        // {
        //     TIM3_CCR1 = (i<<0);
        //     delay();
        // }
        // for(int i=65535; i>= 0; i--)
        // {
        //     TIM3_CCR1 = (i<<0);
        //     delay();
        // }


        // int percent = adc_read();

        // percent = percent;

        // if(percent>1999)
        // {
        //     percent = 1999;
        // }
        // else if(percent<20)
        // {
        //     percent = 0;
        // }

        // ssd1306_Fill(Black);
        // ssd1306_SetCursor(0, 0);
        // ssd1306_WriteInt((int)percent, Font_7x10, color);
        // ssd1306_UpdateScreen();

        // dshot_send(percent, percent, percent, percent);

        // if(percent%2==0)
        // {
        //     dshot_send(60, 60, 60, 60);
        // }
        // else
        // {
        //     dshot_send(50, 50, 50, 50);
        // }

        // dshot_send(700, 800, 50, 200);

        // for(int i=25; i<=900; i++)
        // {
        //     uint32_t time_now = counter;
        //     while(counter < time_now+5)
        //     {
        //         dshot_send(i, i, i, i);
        //     }
        // }
        // for(int i=900; i>=25; i--)
        // {
        //     uint32_t time_now = counter;
        //     while(counter < time_now+5)
        //     {
        //         dshot_send(i, i, i, i);
        //     }
        // }

        // MPU6050_ProcessData(&MPU6050);
        // uint16_t add = 50;
        // spi1_read2(&add, 1, 117);
        // ssd1306_Fill(Black);
        // ssd1306_SetCursor(0, 0);
        // ssd1306_WriteInt(MPU6050.gyro_x_raw, Font_7x10, White);
        // // ssd1306_WriteInt(add, Font_7x10, White);
        // ssd1306_UpdateScreen();

        // spi1_read16(&add, 1, 117);
        // usart6_write("Accel config reg: ");
        // usart6_write_int(add);
        // usart6_write("------------\n");





        // chip_select();
        // delay_ms(100);
        // chip_release();
        // delay_ms(1);

        // uint8_t b = 0x1;
        // spi1_write(&b, 1, 0x1);




        // delay_ms(1);
        // chip_select();

        // spi1_write_byte(0xF5);
        // spi1_write_byte(0);

        // chip_release();




        // usart6_write("HELLO!\n");
        // usart6_write_int(counter);
        // delay_ms(250);
    }

    return 0;
}

void TIM2_IRQHandler(void)
{   
    if(TIM2_SR&(1<<0))
    {
        TIM2_SR &= ~(1);
        // if(transfer_state == TC)
        // {
        //     TIM2_CCR1 = 0;
        // }
    }
    else if(TIM2_SR&(1<<1))
    {
        TIM2_SR &= ~(1<<1);
    }
}

void TIM5_IRQHandler(void)
{   
    if(TIM5_SR&(1<<0))
    {
        TIM5_SR &= ~(1<<0);
    }
    else if(TIM5_SR&(1<<1))
    {
        TIM5_SR &= ~(1<<1);
    }
}

void DMA1_Stream0_IRQHandler(void)
{
    if(DMA1_LISR&(1<<5))
    {
        DMA1_LIFCR |= (1<<5);
        transfer_state_m3 = TC;
        TIM5_CCR3 = 0;
    }
}
void DMA1_Stream1_IRQHandler(void)
{
    if(DMA1_LISR&(1<<11))
    {
        DMA1_LIFCR |= (1<<11);
        transfer_state_m4 = TC;
        TIM5_CCR4 = 0;
    }
}
void DMA1_Stream2_IRQHandler(void)
{
    if(DMA1_LISR&(1<<21))
    {
        DMA1_LIFCR |= (1<<21);
        transfer_state_m1 = TC;
        TIM5_CCR1 = 0;
    }
}
void DMA1_Stream4_IRQHandler(void)
{
    if(DMA1_HISR&(1<<5))
    {
        DMA1_HIFCR |= (1<<5);
        transfer_state_m2 = TC;
        TIM5_CCR2 = 0;
    }
}
void DMA1_Stream5_IRQHandler(void)
{
    if(DMA1_HISR&(1<<11))
    {
        DMA1_HIFCR |= (1<<11);
        // transfer_state_m2 = TC;
        // TIM2_CCR1 = 0;
    }
}
void DMA1_Stream6_IRQHandler(void)
{
    if(DMA1_HISR&(1<<21))
    {
        DMA1_HIFCR |= (1<<21);
        // transfer_state_m1 = TC;
        // TIM2_CCR2 = 0;
    }
}
void DMA1_Stream7_IRQHandler(void)
{
    if(DMA1_HISR&(1<<27))
    {
        DMA1_HIFCR |= (1<<27);
        // transfer_state_m4 = TC;
        // TIM2_CCR4 = 0;
    }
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