

#include "relay.h"                  // Device header

void Relay_Init(void)
{
  GPIO_InitTypeDef  GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void Relay_ON_W(void)
{

	GPIO_SetBits(GPIOA, GPIO_Pin_11);

}
void Relay_OFF_W(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_11);
}


//风扇的开关
void Relay_OFF_F(void)
{

	GPIO_ResetBits(GPIOA, GPIO_Pin_12);

}
void Relay_ON_F(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_12);
}


//补光灯的开关
void Relay_ON_l(void)
{

	GPIO_SetBits(GPIOB, GPIO_Pin_12);

}
void Relay_OFF_l(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
}
