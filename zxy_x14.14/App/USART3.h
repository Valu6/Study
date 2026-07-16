#ifndef __USART3_H
#define __USART3_H

#include "stm32f10x.h"                  // Device header

#include <stdio.h>

#define   UART3INIT	                 0X00	       //初始状态
#define	  UART3START	                 0X01	       //开始接收数据包
#define   UART3OVER	                 0X02	       //接收完成数据包

#define   FRAME_RxClient			       6

extern char        DucReceive3Buff[100];
extern uint8_t     DucUart3State;
extern uint8_t     DucUart3Count;	
extern char        Rx3Data[100];
extern uint8_t     USART3_RxFlag;
extern uint8_t     USART3_RxHEXFlag;
extern uint8_t     USART3_RxCHARFlag;
extern uint16_t     CO2_Value;

void USART3_Init(void);
void USART3_SendByte(uint8_t Byte);
void USART3_SendArray(uint8_t *Array, uint16_t Length);
void USART3_SendString(char *String);
void USART3_SendNumber(uint32_t Number, uint8_t Length);
void USART3_Printf(char *format, ...);

uint8_t USART3_GetRxFlag(void);
uint8_t USART3_GetRxData(void);

#endif
