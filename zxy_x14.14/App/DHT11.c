
#include "DHT11.h"                  // Device header

#include  "Delay.h"

uint8_t DHT11_Buff[4]={0};

void dht11_init(void)
{
	
		GPIO_InitTypeDef GPIO_InitStructure;                          //声明一个结构体变量
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);          //选择PB口外设时钟
	

		GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;                //GPIO模式，赋值为推挽输出模式
		GPIO_InitStructure.GPIO_Pin=GPIO_Pin_8;             //GPIO引脚，赋值为所有引脚
		GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	              //GPIO速度，赋值为50MHz
		GPIO_Init(GPIOB,&GPIO_InitStructure); 	
	
	  GPIO_SetBits(GPIOB,  GPIO_Pin_8);  
	
}

uint8_t dht11_read(uint8_t *buf)
{
	uint32_t t=0;
	int32_t i=0,j=0;
	uint8_t d=0;
	uint8_t *p=buf;
	uint8_t check_sum=0;
	
	GPIO_InitTypeDef GPIO_InitStructure;                          //声明一个结构体变量
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;                //GPIO模式，赋值为推挽输出模式
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_8;             //GPIO引脚，赋值为所有引脚
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	              //GPIO速度，赋值为50MHz
	GPIO_Init(GPIOB,&GPIO_InitStructure); 
	
	GPIO_ResetBits(GPIOB,  GPIO_Pin_8);   //PB11 =0
	Delay_ms(18);
	
	GPIO_SetBits(GPIOB,  GPIO_Pin_8);   //PB11 =1
	Delay_us(18);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;                //GPIO模式，赋值为推挽输出模式
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_8;             //GPIO引脚，赋值为所有引脚
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	              //GPIO速度，赋值为50MHz
	GPIO_Init(GPIOB,&GPIO_InitStructure); 
	

	
	//等待低电平出现
	t=0;
  while(GPIO_ReadInputDataBit(GPIOB,  GPIO_Pin_8)==1)	//while(PGin(9))
	{
		t++;
		Delay_us(1);
		
		if(t >= 4000)
			return 11;
	}

	//用超时检测的方法测量低电平的合法性
	t=0;
	while(GPIO_ReadInputDataBit(GPIOB,  GPIO_Pin_8)==0)
	{
		t++;
		Delay_us(1);
		
		if(t >= 100)
			return 22;
	}	
	
	//用超时检测的方法测量高电平的合法性
	t=0;
	while(GPIO_ReadInputDataBit(GPIOB,  GPIO_Pin_8)==1)
	{
		t++;
		Delay_us(1);
		
		if(t >= 100)
			return 33;
	}	
	
	for(j=0; j<5; j++)
	{
		//接收一个字节的数据
		for(d=0,i=7; i>=0; i--)
		{
			//用超时检测的方法测量低电平的合法性
			t=0;
			while(GPIO_ReadInputDataBit(GPIOB,  GPIO_Pin_8)==0)
			{
				t++;
				Delay_us(1);
				
				if(t >= 100)
					return 44;
			}

			//延时40us （延时时间在28us ~ 70us）
			Delay_us(40);
			
			if(GPIO_ReadInputDataBit(GPIOB,  GPIO_Pin_8)==1)
			{
				d|=1<<i;	//将d变量对应的bit置1
				
				//等待高电平持续完毕
				t=0;
				while(GPIO_ReadInputDataBit(GPIOB,  GPIO_Pin_8)==1)
				{
					t++;
					Delay_us(1);
					
					if(t >= 100)
						return 55;
				}			
			}
		}	
		p[j]=d;
	}
	
	//延时50us，可以忽略通讯结束的低电平
	Delay_us(50);
	
	//计算校验和，检查接收到的数据是否准确
	check_sum = (p[0]+p[1]+p[2]+p[3])&0xFF;
	
	if(check_sum == p[4])
		return 0;
	
	return 66;
}
