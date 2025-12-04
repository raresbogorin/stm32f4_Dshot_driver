#ifndef DSHOT
#define DSHOT

#include <stdint.h>

//DSHOT600
// #define DSHOT_PERIOD 83
// #define HIGH 63
// #define LOW 31

//DSHOT300
#define DSHOT_PERIOD 167
#define HIGH 125
#define LOW 63

//DSHOT150
// #define DSHOT_PERIOD 333
// #define HIGH 250
// #define LOW 125


#define TC 1
#define READY 0


// extern uint16_t dshot_packet;
extern volatile uint8_t transfer_state_m1;
extern volatile uint8_t transfer_state_m2;
extern volatile uint8_t transfer_state_m3;
extern volatile uint8_t transfer_state_m4;

void tim2_setup(void);
void tim5_setup(void);
void dshot_create_packet(uint16_t, uint16_t*);
void dshot_create_buffer(uint32_t*, uint16_t);
void dshot_send_m2(uint16_t);
void dshot_send_m1(uint16_t);
void dshot_send_m3(uint16_t);
void dshot_send_m4(uint16_t);
void dma1_setup(void);
void dma1_setup_tim5(void);
void dshot_send_circ(uint16_t);
void dshot_send2_m2(uint16_t);
void dshot_send2_m1(uint16_t);
void dshot_send2_m3(uint16_t);
void dshot_send2_m4(uint16_t);
void dshot_send2_m2_t5(uint16_t);
void dshot_send2_m1_t5(uint16_t);
void dshot_send2_m3_t5(uint16_t);
void dshot_send2_m4_t5(uint16_t);
void dshot_send(uint16_t v1, uint16_t v2, uint16_t v3, uint16_t v4);
void adc_setup(void);
int adc_read(void);


#endif