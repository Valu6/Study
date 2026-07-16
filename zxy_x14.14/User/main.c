#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED_I2C.h"
#include "DHT11.h"  
#include "relay.h"
#include "AD_DMA.h" 
#include <stdio.h>
#include "string.h"
#include "Atk_mw8266d_uart.h"   
#include "Atk_mw8266d.h"
#include "mqtt.h"
#include "USART3.h"
#include "Timer.h"
int main(void)	
{
	float     Temp_Value=0;
	float     Humi_Value=0;
	uint16_t Co2;
  uint8_t C5=0,C4=0,C3=0,C2=0;
	uint16_t  Light_Value=0;
	uint16_t  Soil_Value=0;
  float temp_soil = 0;
	float temp_light= 0;
	
  extern volatile uint8_t mqtt_busy;
	uint16_t count1 = 0;
	
	extern volatile uint8_t Auto_flag;
  extern volatile uint8_t Fan_flag;
  extern volatile uint8_t Relay_flag;
  extern volatile uint8_t Led_flag;
	extern volatile uint8_t water_pump_flag; 
	extern volatile uint8_t Servo_flag;   

	dht11_init();
	AD_DMA_Init();
	Relay_Init();
	USART3_Init();
	atk_mw8266d_uart_init(115200);	
	
	Delay_ms(500); 
	OLED_Init();
	Delay_ms(200); // OLED初始化后延时
	OLED_Clear();
  Mqtt_Init();
	OLED_Clear();
		      
	TIM1_PWM_Init(1999, 719);

  OLED_ShowChinese(1, 4, 22);          //汉显：
	OLED_ShowChinese(1, 6, 24);          //汉显：
	OLED_ShowChinese(1, 8, 26);          //汉显：
	OLED_ShowChinese(1, 10, 28);          //汉显：
	OLED_ShowChinese(1, 12, 30);         //汉显：

	OLED_ShowString(2, 1, "T:00.0");     //温度：00.0℃
	OLED_ShowChinese(2, 7, 32);          //汉显：℃
	OLED_ShowString(2, 10, "H:00.0%");    //湿度：00.0%
	OLED_ShowString(3, 1, "Co2:");
  OLED_ShowString(3,11,"AUTO:");
	OLED_ShowString(4, 1, "S:0000");       //土壤：0000
	OLED_ShowString(4, 9, "L:0000Lx");     //光照：0000lx	
	Set_Servo_Angle(0);
	
	while(1)
	{		

	if(mqtt_busy == 0)
{
    uint8_t *data = atk_mw8266d_uart_rx_get_frame();
    if(data != NULL) {
        check_water_pump_command((char*)data);
        check_Led_command((char*)data);
        check_Relay_command((char*)data);
        check_Fan_command((char*)data);
        check_Auto_command((char*)data);
        check_Servo_command((char*)data);

        atk_mw8266d_uart_rx_restart(); 
    }
}
		
		if(Auto_flag == 1){//自动模式
			
			
						if (Soil_Value < 25 ) // 阈值根据实际传感器调整
            {
                Relay_ON_W(); 
            }
            else if (Soil_Value > 40 ) // 迟滞比较，防止频繁跳变
            {
                Relay_OFF_W();
            }
						
//            // --- 自动风扇逻辑 (示例：温度高于30度开启) ---
//            if (Temp_Value > 30.0 )
//            {
//                // 开启风扇代码
//                 Relay_ON_F();
//            }
//            else if (Temp_Value <= 28.0 ) // 添加迟滞防止频繁切换
//            {
//                // 关闭风扇代码
//                Relay_OFF_F();
//            }
            //            // --- 自动风扇逻辑 (示例：温度高于30度开启) ---
            if (Humi_Value > 52 )
            {
                // 开启风扇代码
                 Relay_ON_F();
            }
            else if (Humi_Value <=50 ) // 添加迟滞防止频繁切换
            {
                // 关闭风扇代码
                Relay_OFF_F();
            }
						
            // --- 自动补光逻辑 (示例：光照低于500开启LED) ---
            if (Light_Value < 100 )
            {
                Relay_ON_l();
  
            }
            else if (Light_Value >= 150) // 添加迟滞
            {
                Relay_OFF_l();
            }
						
						
						
						 if (Co2 < 200 )
            {
                Relay_ON_F();
  
            }
            else if (Co2 >= 450 ) // 添加迟滞
            {
                Relay_OFF_F();
            }
						
						
						
						if (Light_Value >400)
            {
                Set_Servo_Angle(90);
		           Delay_ms(1000);
  
            }
            else if (Light_Value < 320 ) // 添加迟滞
            {
                Set_Servo_Angle(0);
		          Delay_ms(1000);
            }
		   }
		
	else{//手动模式
					
		if(water_pump_flag == 1){ Relay_ON_W();}
		else {Relay_OFF_W(); }
		
    if(Fan_flag == 1) {Relay_ON_F();}
		else{ Relay_OFF_F();}
		
     if(Led_flag == 1) {Relay_ON_l();}
		else { Relay_OFF_l();}
		
		
		 if(Servo_flag == 1) 
			 {Set_Servo_Angle(90);
		 Delay_ms(1000);}
		else 
			{ Set_Servo_Angle(0);
		 Delay_ms(1000);}
		 
    if(get_command_received_flag()) {
    clear_command_received_flag();
    // 可以在这里添加其他处理逻辑
      }
			
		}

		dht11_read(DHT11_Buff);                                        //读取温湿度传感器数据
		OLED_ShowNum(2, 3, DHT11_Buff[2], 2);                             //温度整数部分
		OLED_ShowNum(2, 6, DHT11_Buff[3], 1);                             //温度小数数部分
		Temp_Value=(((float)DHT11_Buff[2]*10+(float)DHT11_Buff[3])/10.0); //将温度值转换成浮点小数
		OLED_ShowNum(2, 12, DHT11_Buff[0], 2);                              //湿度整数部分
		OLED_ShowNum(2, 15, DHT11_Buff[1], 1);                              //湿度小数数部分
		Humi_Value=(((float)DHT11_Buff[0]*10+(float)DHT11_Buff[1])/10.0);   //将湿度值转换成浮点小数
		
		C5=CO2_Value%10;                                    //个位数
		C4=CO2_Value/10%10;                                //十位数		
		C3=CO2_Value/100%10;                                //百位数
		C2=CO2_Value/1000%10;
		Co2=(C2*1000)+(C3*100)+(C4*10)+C5;
		
		OLED_ShowNum(3, 5, C2, 1);    
		OLED_ShowNum(3, 6, C3, 1); 			//二氧化碳传感器
		OLED_ShowNum(3, 7, C4, 1); 
		OLED_ShowNum(3, 8, C5, 1); 
		OLED_ShowNum(3, 16, Auto_flag, 1);
		
		temp_soil = -0.0375f * (3300.0f * AD_Value[0] / 4095.0f) + 124.25f;
     if (temp_soil < 0) temp_soil = 0; // 防止负数导致uint16溢出
     Soil_Value = (uint16_t)temp_soil;
		 OLED_ShowNum(4, 3, Soil_Value, 4);                       //土壤湿度传感器 
		
    temp_light = -0.29f * (3300.0f * AD_Value[1] / 4095.0f) + 512.30f;
     if (temp_light < 0) temp_light = 0; // 防止负数导致uint16溢出
     Light_Value = (uint16_t)temp_light;
		OLED_ShowNum(4, 11, Light_Value, 4);                                //光照传感器
		

    if(count1==15){				
    atk_mw8266d_uart_rx_restart();
		sendData(Temp_Value,Humi_Value, Co2,  Light_Value,  Soil_Value, Auto_flag, Fan_flag, Led_flag, water_pump_flag, Servo_flag);

		count1 = 0;       
		}
		count1++;
// 清除命令接收标志位				
  }
}


