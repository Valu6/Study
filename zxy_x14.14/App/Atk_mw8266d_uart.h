/**
 ****************************************************************************************************
 * @file        atk_mw8266d_uart.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2022-06-21
 * @brief       ATK-MW8266D模块UART接口驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 MiniSTM32 V4开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 ****************************************************************************************************
 */

#ifndef __ATK_MW8266D_UART_H
#define __ATK_MW8266D_UART_H

#include "stm32f10x.h"                  // Device header


//#include "./SYSTEM/sys/sys.h"

/* 引脚定义 */
#define ATK_MW8266D_UART_TX_GPIO_PORT           GPIOA
#define ATK_MW8266D_UART_TX_GPIO_PIN            GPIO_PIN_2
#define ATK_MW8266D_UART_TX_GPIO_CLK_ENABLE()   do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) /* PA口时钟使能 */

#define ATK_MW8266D_UART_RX_GPIO_PORT           GPIOA
#define ATK_MW8266D_UART_RX_GPIO_PIN            GPIO_PIN_3
#define ATK_MW8266D_UART_RX_GPIO_CLK_ENABLE()   do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) /* PA口时钟使能 */

#define ATK_MW8266D_UART_INTERFACE              USART2
#define ATK_MW8266D_UART_IRQn                   USART2_IRQn
#define ATK_MW8266D_UART_IRQHandler             USART2_IRQHandler
#define ATK_MW8266D_UART_CLK_ENABLE()           do{ __HAL_RCC_USART2_CLK_ENABLE(); }while(0) /* UART2时钟使能 */

/* UART收发缓冲大小 */
#define ATK_MW8266D_UART_RX_BUF_SIZE            200
#define ATK_MW8266D_UART_TX_BUF_SIZE            200

/* 操作函数 */
void atk_mw8266d_uart_printf(char *fmt, ...);       /* ATK-MW8266D UART printf */
void atk_mw8266d_uart_rx_restart(void);             /* ATK-MW8266D UART重新开始接收数据 */
uint8_t *atk_mw8266d_uart_rx_get_frame(void);       /* 获取ATK-MW8266D UART接收到的一帧数据 */
uint16_t atk_mw8266d_uart_rx_get_frame_len(void);   /* 获取ATK-MW8266D UART接收到的一帧数据的长度 */
void atk_mw8266d_uart_init(uint32_t baudrate);      /* ATK-MW8266D UART初始化 */


void USART2_SendByte(uint8_t Byte);
void USART2_SendArray(uint8_t *Array, uint16_t Length);
void USART2_SendString(char *String);
void USART2_SendNumber(uint32_t Number, uint8_t Length);
void USART2_Printf(char *format, ...);


extern char        DucReceive2Buff[];
extern uint8_t     DucUart2State;
extern uint8_t     DucUart2Count;	
extern char        Rx2Data[];
extern uint8_t     USART2_RxFlag;
extern uint16_t    USART2_RxData;

uint8_t get_water_pump_flag(void);
uint8_t get_command_received_flag(void);
void clear_command_received_flag(void);

uint8_t check_water_pump_command(const char* data);
uint8_t check_Led_command(const char* data);
uint8_t check_Relay_command(const char* data);
uint8_t check_Fan_command(const char* data);
uint8_t check_Auto_command(const char* data);
uint8_t check_Servo_command(const char* data);
 void demo_show_ip(char *buf);
#define NULL 0

#endif
