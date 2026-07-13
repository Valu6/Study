#ifndef __HX711_H
#define	__HX711_H
#include "main.h"

 
#define HX711_SCK_H				HAL_GPIO_WritePin(HX711_SCK_GPIO_Port, HX711_SCK_Pin, GPIO_PIN_SET)
#define HX711_SCK_L				HAL_GPIO_WritePin(HX711_SCK_GPIO_Port, HX711_SCK_Pin, GPIO_PIN_RESET)
 
#define HX711_DOUT					HAL_GPIO_ReadPin(HX711_DOUT_GPIO_Port,HX711_DOUT_Pin)
 
 

unsigned long HX711_GetData(void);

void delay_us(uint32_t us);


#endif 
