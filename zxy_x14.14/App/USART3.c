

#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>

#include "USART3.h"

char Rx3Data[100];			       //定义接收数据包数组，数据包格式"@MSG\r\n"  如：“@LED1_ON\r\n”

char        DucReceive3Buff[]={"0"};
uint8_t     DucUart3State=UART3INIT;
uint8_t     DucUart3Count=0;
//char Hstring[]={"HelloWorld ME \r\n"};
uint8_t     USART3_RxData=0;		//定义串口接收的数据变量
uint8_t     USART3_RxFlag=0;		//定义串口接收的标志位变量
uint8_t     USART3_RxHEXFlag=0;
uint8_t     USART3_RxCHARFlag=0;

uint16_t    CO2_Value=0;
/**
  * 函    数：串口初始化
  * 参    数：无
  * 返 回 值：无
  */
void USART3_Init(void)
{
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);	//开启USART3的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	//开启GPIOB的时钟
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);					//将PA9引脚初始化为复用推挽输出  TX
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);					//将PA10引脚初始化为上拉输入  Rx
	
	/*USART初始化*/
	USART_InitTypeDef USART_InitStructure;					//定义结构体变量
	USART_InitStructure.USART_BaudRate = 9600;				//波特率
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;	//硬件流控制，不需要
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;	//模式，发送模式和接收模式均选择
	USART_InitStructure.USART_Parity = USART_Parity_No;		//奇偶校验，不需要
	USART_InitStructure.USART_StopBits = USART_StopBits_1;	//停止位，选择1位
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;		//字长，选择8位
	USART_Init(USART3, &USART_InitStructure);				//将结构体变量交给USART_Init，配置USART1
	
	/*中断输出配置*/
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);			//开启串口接收数据的中断
	
	/*NVIC中断分组*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);			//配置NVIC为分组2
	
	/*NVIC配置*/
	NVIC_InitTypeDef NVIC_InitStructure;					//定义结构体变量
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;		//选择配置NVIC的USART1线
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//指定NVIC线路使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;		//指定NVIC线路的抢占优先级为1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;		//指定NVIC线路的响应优先级为1
	NVIC_Init(&NVIC_InitStructure);							//将结构体变量交给NVIC_Init，配置NVIC外设
	
	/*USART使能*/
	USART_Cmd(USART3, ENABLE);								//使能USART1，串口开始运行
}

/**
  * 函    数：串口发送一个字节
  * 参    数：Byte 要发送的一个字节
  * 返 回 值：无
  */
void USART3_SendByte(uint8_t Byte)
{
	USART_SendData(USART3, Byte);		//将字节数据写入数据寄存器，写入后USART自动生成时序波形
	while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);	//等待发送完成
	/*下次写入数据寄存器会自动清除发送完成标志位，故此循环后，无需清除标志位*/
}

/**
  * 函    数：串口发送一个数组
  * 参    数：Array 要发送数组的首地址
  * 参    数：Length 要发送数组的长度
  * 返 回 值：无
  */
void USART3_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)		//遍历数组
	{
		USART3_SendByte(Array[i]);		//依次调用USART1_SendByte发送每个字节数据
	}
}

/**
  * 函    数：串口发送一个字符串
  * 参    数：String 要发送字符串的首地址
  * 返 回 值：无
  */
void USART3_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)//遍历字符数组（字符串），遇到字符串结束标志位后停止
	{
		USART3_SendByte(String[i]);		//依次调用USART1_SendByte发送每个字节数据
	}
}

/**
  * 函    数：次方函数（内部使用）
  * 返 回 值：返回值等于X的Y次方
  */
uint32_t USART3_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//设置结果初值为1
	while (Y --)			//执行Y次
	{
		Result *= X;		//将X累乘到结果
	}
	return Result;
}

/**
  * 函    数：串口发送数字
  * 参    数：Number 要发送的数字，范围：0~4294967295
  * 参    数：Length 要发送数字的长度，范围：0~10
  * 返 回 值：无
  */
void USART3_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		//根据数字长度遍历数字的每一位
	{
		USART3_SendByte(Number / USART3_Pow(10, Length - i - 1) % 10 + '0');	//依次调用USART1_SendByte发送每位数字
	}
}

/**
  * 函    数：使用printf需要重定向的底层函数
  * 参    数：保持原始格式即可，无需变动
  * 返 回 值：保持原始格式即可，无需变动
  */
//int fputc(int ch, FILE *f)
//{
//	USART1_SendByte(ch);			//将printf的底层重定向到自己的发送字节函数
//	return ch;
//}

/**
  * 函    数：自己封装的prinf函数
  * 参    数：format 格式化字符串
  * 参    数：... 可变的参数列表
  * 返 回 值：无
  */
//void USART1_Printf(char *format, ...)
//{
//	char String[100];				//定义字符数组
//	va_list arg;					//定义可变参数列表数据类型的变量arg
//	va_start(arg, format);			//从format开始，接收参数列表到arg变量
//	vsprintf(String, format, arg);	//使用vsprintf打印格式化字符串和参数列表到字符数组中
//	va_end(arg);					//结束变量arg
//	USART1_SendString(String);		//串口发送字符数组（字符串）
//}

/**
  * 函    数：获取串口接收标志位
  * 参    数：无
  * 返 回 值：串口接收标志位，范围：0~1，接收到数据后，标志位置1，读取后标志位自动清零
  */
uint8_t USART3_GetRxFlag(void)
{
	if (USART3_RxFlag == 1)			//如果标志位为1
	{
		USART3_RxFlag = 0;
		return 1;					//则返回1，并自动清零标志位
	}
	return 0;						//如果标志位为0，则返回0
}

/**
  * 函    数：获取串口接收的数据
  * 参    数：无
  * 返 回 值：接收的数据，范围：0~255
  */
uint8_t USART3_GetRxData(void)
{
	return USART3_RxData;			//返回接收的数据变量
}

/**
  * 函    数：USART1中断函数
  * 参    数：无
  * 返 回 值：无
  * 注意事项：此函数为中断函数，无需调用，中断触发后自动执行
  *           函数名为预留的指定名称，可以从启动文件复制
  *           请确保函数名正确，不能有任何差异，否则中断函数将不能进入
  * 数据格式：0xFF 0x01 0x02 0x03 0x04 0xFE
  */
void USART3_IRQHandler(void)
{
	uint8_t temp_buf,i=0;
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)		//判断是否是USART3的接收事件触发的中断
	{
		  temp_buf=USART_ReceiveData(USART3);
     if(DucUart3State==UART3INIT)
		 {
			 if((temp_buf==0x2C)||(temp_buf=='@'))             //接收到HEX的帧头“0x01”或文本帧头“@”
			 {
				 DucUart3State=UART3START;                         //接收到帧头
         DucReceive3Buff[DucUart3Count]=temp_buf;          //把帧头存放在DucReceiveBuff[0]
 				 DucUart3Count+=1;			                           //接收计数器+1	 
			 }
		 }
		 else if(DucUart3State==UART3START)
		 {
			 if((uint8_t)DucReceive3Buff[0]==0x2C)              //接收数据为HEX数据包 帧头=0x01 并将数据强制转换成uint8_t型
			 {
					DucReceive3Buff[DucUart3Count]=temp_buf;
					DucUart3Count+=1;
					if(DucUart3Count==FRAME_RxClient)
					{
						if((uint8_t)DucReceive3Buff[0]==0x2C)  //判断帧尾是否为“0xFE”
							{
								DucUart3State=UART3OVER;
								for(i=0;i<FRAME_RxClient;i++)
								{
										Rx3Data[i]=(uint8_t)DucReceive3Buff[i];
								}		
								CO2_Value=(uint16_t)(Rx3Data[1]*256|Rx3Data[2]);
								DucUart3Count=0;
								DucUart3State=UART3INIT;
								USART3_RxFlag = 1;
								USART3_RxHEXFlag=1;
							}
							else
							{						
								DucUart3Count=0;
								DucUart3State=UART3INIT;
							}
					}
				}
		 
			  else if (DucReceive3Buff[0]=='@')                      //接收数据为文本数据包 帧头=‘@’           
				{					
					DucReceive3Buff[DucUart3Count]=temp_buf;
					DucUart3Count+=1;
					if((DucReceive3Buff[DucUart3Count-2]=='\r')&&(DucReceive3Buff[DucUart3Count-1]=='\n'))  //文本数据包结束符‘\r\n’,即回车换行
					{														
						    DucUart3State=UART3OVER;
								for(i=0;i<DucUart3Count-3;i++)
								{
										Rx3Data[i]=DucReceive3Buff[i+1];     //去掉帧头和帧尾，将文本数据存放在RxData数组中
								}		
								Rx3Data[DucUart3Count-3]='\0';           //将接收到文本数据最后一位添加结束符‘\0’
								DucUart3Count=0;
								DucUart3State=UART3INIT;
								USART3_RxFlag = 1;
								USART3_RxCHARFlag=1;
					}
				}
		 }
	
	USART_ClearITPendingBit(USART3, USART_IT_RXNE);			   //清除USART1的RXNE标志位
																//读取数据寄存器会自动清除此标志位
	}															//如果已经读取了数据寄存器，也可以不执行此代码
}

