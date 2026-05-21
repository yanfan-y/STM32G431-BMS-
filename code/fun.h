#ifndef _fun_h
#define _fun_h

#include "stm32g4xx.h"


void  led_show(uint8_t led,uint8_t mode);
uint8_t key_scan();
double get_adc(ADC_HandleTypeDef *hadc);
void key_show();
void lcd_show();
void  uart_show();
extern  uint8_t re_data;
void  key1();
#endif