#ifndef __USART1_H
#define __USART1_H

#include "stm32f10x.h"                  // Device header

#include <stdio.h>

#define   UARTINIT	                 0X00	       //初始状态
#define	  UARTSTART	                 0X01	       //开始接收数据包
#define   UARTOVER	                 0X02	       //接收完成数据包

#define   FRAME_RxClient1		       8

extern char        DucReceiveBuff[100];
extern uint8_t     DucUartState;
extern uint8_t     DucUartCount;	
extern char        RxData[100];
extern uint8_t     USART1_RxFlag;

void USART1_Init(void);
void USART1_SendByte(uint8_t Byte);
void USART1_SendArray(uint8_t *Array, uint16_t Length);
void USART1_SendString(char *String);
void USART1_SendNumber(uint32_t Number, uint8_t Length);
void USART1_Printf(char *format, ...);

uint8_t USART1_GetRxFlag(void);
uint8_t USART1_GetRxData(void);


#endif
