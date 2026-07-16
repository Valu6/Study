#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "stm32f10x.h"
#include "Atk_mw8266d_uart.h"
#include "USART1.h"
#include "Atk_mw8266d.h"

// 全局标志位定义
volatile uint8_t water_pump_flag = 0; 
volatile uint8_t Auto_flag = 1;
volatile uint8_t Fan_flag = 0;
volatile uint8_t Relay_flag = 0;
volatile uint8_t Led_flag = 0;
volatile uint8_t Servo_flag = 0;
volatile uint8_t command_received = 0; 

// 接收状态机结构体
static struct {
    uint8_t buf[ATK_MW8266D_UART_RX_BUF_SIZE];
    struct {
        uint16_t len : 20;
        uint16_t finsh : 1;
    } sta;
} g_uart_rx_frame = {0};

/**
 * @brief 检查是否接收到水泵控制命令 (在主循环中调用)
 * @param data: 接收的数据字符串
 * @retval 1: 接收到命令并处理，0: 未接收到命令
 */
uint8_t check_water_pump_command(const char* data) {
    if (strstr(data, "\"waterpump\":1") != NULL) {
        water_pump_flag = 1;
        command_received = 1;
        return 1;
    } else if (strstr(data, "\"waterpump\":0") != NULL) {
        water_pump_flag = 0;
        command_received = 1;
        return 1;
    }
    return 0;
}

/**
 * @brief 检查是否接收到LED控制命令
 */
uint8_t check_Led_command(const char* data) {
    if (strstr(data, "\"LEDSwitch\":1") != NULL) {
        Led_flag = 1;
        command_received = 1;
        return 1;
    } else if (strstr(data, "\"LEDSwitch\":0") != NULL) {
        Led_flag = 0;
        command_received = 1;
        return 1;
    }
    return 0;
}

/**
 * @brief 检查是否接收到继电器控制命令
 */
uint8_t check_Relay_command(const char* data) {
    if (strstr(data, "\"Relay\":1") != NULL) {
        Relay_flag = 1;
        command_received = 1;
        return 1;
    } else if (strstr(data, "\"Relay\":0") != NULL) {
        Relay_flag = 0;
        command_received = 1;
        return 1;
    }
    return 0;
}

/**
 * @brief 检查是否接收到风扇控制命令
 */
uint8_t check_Fan_command(const char* data) {
    if (strstr(data, "\"fan\":1") != NULL) {
        Fan_flag = 1;
        command_received = 1;
        return 1;
    } else if (strstr(data, "\"fan\":0") != NULL) {
        Fan_flag = 0;
        command_received = 1;
        return 1;
    }
    return 0;
}

/**
 * @brief 检查是否接收到自动模式控制命令
 */
uint8_t check_Auto_command(const char* data) {
    if (strstr(data, "\"auto\":1") != NULL) {
        Auto_flag = 1;
        command_received = 1;
        return 1;
    } else if (strstr(data, "\"auto\":0") != NULL) {
        Auto_flag = 0;
        command_received = 1;
        return 1;
    }
    return 0;
}

uint8_t check_Servo_command(const char* data) {
    if (strstr(data, "\"servo\":1") != NULL) {
        Servo_flag = 1;
        command_received = 1;
        return 1;
    } else if (strstr(data, "\"servo\":0") != NULL) {
        Servo_flag = 0;
        command_received = 1;
        return 1;
    }
    return 0;
}

/**
 * @brief ATK-MW8266D UART printf
 */
void atk_mw8266d_uart_printf(char *fmt, ...) {
    char String[512];
    va_list arg;
    va_start(arg, fmt);
    vsprintf(String, fmt, arg);
    va_end(arg);
    USART2_SendString(String);
}

/**
 * @brief ATK-MW8266D UART重新开始接收数据
 * @note 必须在处理完数据后调用此函数重置缓冲区
 */
void atk_mw8266d_uart_rx_restart(void) {
    g_uart_rx_frame.sta.len = 0;
    g_uart_rx_frame.sta.finsh = 0;
}

/**
 * @brief 获取ATK-MW8266D UART接收到的一帧数据
 * @retval NULL: 未接收到一帧数据; 其他: 接收到的一帧数据
 * @note 调用此函数获取数据后，必须手动调用 atk_mw8266d_uart_rx_restart 清除状态
 */
uint8_t *atk_mw8266d_uart_rx_get_frame(void) {
    if (g_uart_rx_frame.sta.finsh == 1) {
        g_uart_rx_frame.buf[g_uart_rx_frame.sta.len] = '\0';
        return g_uart_rx_frame.buf;
    } else {
        return NULL;
    }
}

/**
 * @brief ATK-MW8266D UART初始化
 */
void atk_mw8266d_uart_init(uint32_t baudrate) {
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    // TX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    // RX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = baudrate;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_Init(USART2, &USART_InitStructure);

    // 中断配置
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
    USART_ITConfig(USART2, USART_IT_IDLE, ENABLE);
    USART_ITConfig(USART2, USART_IT_ORE, ENABLE); // 溢出中断

    // NVIC配置
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(USART2, ENABLE);
}

/**
 * @brief ATK-MW8266D UART中断回调函数 (ISR)
 * @note 仅负责数据接收和帧结束检测，不处理业务逻辑
 */
void ATK_MW8266D_UART_IRQHandler(void) {
    uint8_t tmp;
    __IO uint32_t tmpreg;
    
    // 1. 接收数据寄存器非空 (RXNE)
    if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET) {
        tmp = USART_ReceiveData(USART2);
        
        // 缓冲区未满时存入数据
        if (g_uart_rx_frame.sta.len < (ATK_MW8266D_UART_RX_BUF_SIZE - 1)) {
            g_uart_rx_frame.buf[g_uart_rx_frame.sta.len] = tmp;
            g_uart_rx_frame.sta.len++;
        }
        // 清除标志位
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }

    // 2. 溢出错误处理 (ORE)
    if (USART_GetITStatus(USART2, USART_IT_ORE) != RESET) {
        tmpreg = USART2->SR;
        tmpreg = USART2->DR;
        (void)tmpreg;
        USART_ClearITPendingBit(USART2, USART_IT_ORE);
    }

    // 3. 总线空闲中断 (IDLE) - 一帧数据接收完成
    if (USART_GetITStatus(USART2, USART_IT_IDLE) != RESET) {
        // 必须先读SR，再读DR才能清除IDLE标志
        tmpreg = USART2->SR; 
        tmpreg = USART2->DR;
        (void)tmpreg;

        // 标记接收完成，不在此处解析数据
        if(g_uart_rx_frame.sta.len > 0) {
            g_uart_rx_frame.sta.finsh = 1;
        }
        USART_ClearITPendingBit(USART2, USART_IT_IDLE);
    }
}

// ========== 以下为通用串口发送函数 (保持不变) ==========

void USART2_SendByte(uint8_t Byte) {
    USART_SendData(USART2, Byte);
    while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
}

void USART2_SendArray(uint8_t *Array, uint16_t Length) {
    for (int i = 0; i < Length; i++) {
        USART2_SendByte(Array[i]);
    }
}

void USART2_SendString(char *String) {
    while (*String != '\0') {
        USART2_SendByte(*String++);
    }
}

uint32_t USART2_Pow(uint32_t X, uint32_t Y) {
    uint32_t Result = 1;
    while (Y--) Result *= X;
    return Result;
}

void USART2_SendNumber(uint32_t Number, uint8_t Length) {
    for (int i = 0; i < Length; i++) {
        USART2_SendByte(Number / USART2_Pow(10, Length - i - 1) % 10 + '0');
    }
}

void USART2_Printf(char *format, ...) {
    char String[100];
    va_list arg;
    va_start(arg, format);
    vsprintf(String, format, arg);
    va_end(arg);
    USART2_SendString(String);
}

// ========== 状态获取函数 ==========

uint8_t get_water_pump_flag(void) {
    return water_pump_flag;
}

uint8_t get_command_received_flag(void) {
    return command_received;
}

void clear_command_received_flag(void) {
    command_received = 0;
}

void demo_show_ip(char *buf) {
    // 空实现或保留原有逻辑
}
