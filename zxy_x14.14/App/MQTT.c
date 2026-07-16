
#include "mqtt.h"                  // Device header
#include  "Delay.h"
#include "OLED_I2C.h"
#include <stdio.h>
#include "string.h"

#include "Atk_mw8266d_uart.h"   
#include "Atk_mw8266d.h"

  
//初始化，开机时连接阿里云，显示连接进度

void Mqtt_Init(void)
{
 		uint8_t ret=1;			
	  uint8_t i=0;

//		printf("系统启动,需要等待(%d)秒..................\r\n", STABLE_TIMES);
		OLED_ShowString(1, 1, "                ");       
		OLED_ShowString(1, 1, "sys init...");
		OLED_ShowString(2, 1, "                ");
	  OLED_ShowString(2, 1, "waiting for:");
		for(i = 0;i <= STABLE_TIMES;i++)
		{
				Delay_ms(1000);
//				printf("%d ", 3-i);
			  OLED_ShowNum(2, 13, 3-i, 2);      
			  
		}
//		printf("\r\n");
		
		ret =atk_mw8266d_at_test();  
	  OLED_Clear();
		if(ret==0)                       //esp8266测试成功
		{
       OLED_ShowString(1, 1, "sys init ok");
//			 printf("系统启动成功！\r\n");
		}
		else                       
		{
//			printf("系统启动失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "sys failed...");
				
			}			
		}
	  Delay_ms(1000);
		OLED_Clear();

//		printf("系统重启...！\r\n");
		OLED_ShowString(1, 1, "sys reset...");
		ret =atk_mw8266d_sw_reset();                                                          //软件复位
    OLED_Clear();
		if(ret==0)                       //esp8266测试成功
		{
       OLED_ShowString(1, 1, "sys reset ok");
//			 printf("系统重启成功！\r\n");
		}
		else                       
		{
//			printf("系统重启失败失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "sys reset failed");
				
			}			
		}
	  Delay_ms(1000);
    OLED_Clear();

//		printf("WiFi模式设置...！\r\n");
		OLED_ShowString(1, 1, "set mode...");    
		ret=atk_mw8266d_set_mode(1);                   //设置WIFI模式为STA模式
		if(ret==0)                                     //WIFI模式设置成功
		{
//       OLED_ShowString(1, 1, "set mode ok");
//			 printf("WiFi模式设置成功！\r\n");
		}
		else                       
		{
//			printf("WiFi模式设置失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "set mode failed");
				
			}			
		}
		Delay_ms(1000);
    OLED_Clear();

//		printf("WiFi连接.....！\r\n");
		OLED_ShowString(1, 1, "WiFi connect...");    		
		ret= atk_mw8266d_join_ap(MQTT_WIFI_SSID, MQTT_WIFI_PWD);      //连接WIFI 
		if(ret==0)                                                    //WIFI连接成功
		{
       OLED_ShowString(1, 1, "WiFi connect ok");
//			 printf("WIFI连接成功！\r\n");
		}
		else                       
		{
//			printf("WiFi连接失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "WiFi connect err");
				
			}			
		}
		Delay_ms(1000);
    OLED_Clear();		

		
//		printf("连接阿里云域名.....！\r\n");
		OLED_ShowString(1, 1, "Aliyun connect..");  
		ret= atk_mw8266d_connect_aliyun(ALIYUN_IP);
		OLED_Clear();
		if(ret==0)                                                    //阿里云域名连接成功
		{
       OLED_ShowString(1, 1, "aliyun join ok");
//			 printf("阿里云域名连接成功！\r\n");
		}
		else                       
		{
//			printf("阿里云域名失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "aliyun join err");
				
			}			
		}
		Delay_ms(1000);
    OLED_Clear();		

		
//		printf("阿里云用户配置.....！\r\n");
		OLED_ShowString(1, 1, "Aliyun usercfg..");  	
		ret= atk_mw8266d_aliyun_usercfg(MQTT_USARNAME, MQTT_PASSWD);
		OLED_Clear();
		if(ret==0)                                                    //阿里云用户配置成功
		{
       OLED_ShowString(1, 1, "usercfg ok");
//			 printf("阿里云用户配置成功！\r\n");
		}
		else                       
		{
//			printf("阿里云用户配置失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "usercgf err");
				
			}			
		}		
		Delay_ms(1000);
    OLED_Clear();	

//		printf("阿里云cliendid配置.....！\r\n");
		OLED_ShowString(1, 1, "Aliyun cliendid..");  
	  ret= 	atk_mw8266d_aliyun_cliendid(MQTT_CLIENTID);
		OLED_Clear();
		if(ret==0)                                                    //阿里云cliendid配置成功
		{
       OLED_ShowString(1, 1, "cliendid ok");
//			 printf("阿里云cliendid配置成功！\r\n");
		}
		else                       
		{
//			printf("阿里云cliendid配置失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "usercgf err");
				
			}			
		}		
		Delay_ms(1000);
    OLED_Clear();			
	
//		printf("连接阿里云服务器.....！\r\n");
		OLED_ShowString(1, 1, "Aliyun connect.."); 
	  ret=atk_mw8266d_connect_aliyun_server(MQTT_SERVERIP);
		OLED_Clear();
		if(ret==0)                                                    //连接阿里云服务器成功
		{
       OLED_ShowString(1, 1, "Aliyun ok");
//			 printf("阿里云服务器连接成功！\r\n");
		}
		else                       
		{
//			printf("阿里云服务器连接失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "Aliyun err");
				
			}			
		}		
		Delay_ms(1000);
    OLED_Clear();	
	
//		printf("阿里云订阅属性设置.....！\r\n");
		OLED_ShowString(1, 1, "Aliyun setsub.."); 
	  ret=atk_mw8266d_aliyun_setsub(MQTT_SUBTOPIC);
		OLED_Clear();		
		if(ret==0)                                                    //阿里云订阅属性设置成功
		{
       OLED_ShowString(1, 1, "setsub ok");
//			 printf("阿里云订阅属性设置成功！\r\n");
		}
		else                       
		{
//			printf("阿里云订阅属性设置失败！\r\n");
			while(1)
			{
				OLED_ShowString(1, 1, "setsub err");		
			}			
		}		
		Delay_ms(1000);
    OLED_Clear();	
		
//		ret=atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,PUMP,0,0);
//		Delay_ms(1000);
//		ret=atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,FAN,0,0);
//		Delay_ms(1000);
//		ret=atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,LED,0,0);
//		Delay_ms(1000);
//		ret=atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,FLAME,1,0);
//		Delay_ms(1000);
//		atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,HUMI,22,1); 
//		Delay_ms(1000);
}		

/*
该指令用于配置 ESP8266 模块的 SNTP（简单网络时间协议）服务器。
具体来说，这个 AT 指令是用来设置 ESP8266 从指定的 NTP 服务器获取时间。
*/
uint8_t atk_mw8266d_connect_aliyun(char *aliyun_ip)
{
    uint8_t ret;
    char cmd[100];
    
    sprintf(cmd, "AT+CIPSNTPCFG=1,8,\"%s\"", aliyun_ip);
    ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}
/*
该指令用于配置 ESP8266 模块的 MQTT 用户配置。具体来说，
这个 AT 指令是用来设置 MQTT 客户端的用户名和密码。
*/
uint8_t atk_mw8266d_aliyun_usercfg(char *username, char *passwd)
{
    uint8_t ret;
    char cmd[128];
    
    sprintf(cmd, "AT+MQTTUSERCFG=0,1,\"1\",\"%s\",\"%s\",0,0,\"\"",username,passwd);
	  ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}


uint8_t atk_mw8266d_aliyun_cliendid(char *cliendid)
{
    uint8_t ret;
    char cmd[200];
    
    sprintf(cmd, "AT+MQTTCLIENTID=0,\"%s\"",cliendid);
	  ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }	
}	

uint8_t atk_mw8266d_connect_aliyun_server(char *server_ip)
{
    uint8_t ret;
    char cmd[200];
    
    sprintf(cmd, "AT+MQTTCONN=0,\"%s\",1883,1",server_ip);
	  ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

uint8_t atk_mw8266d_aliyun_setsub(char *subtopic)
{
    uint8_t ret;
    char cmd[200];
    
    sprintf(cmd, "AT+MQTTSUB=0,\"%s\",1",subtopic);
	  ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

//uint8_t atk_mw8266d_send_data_aliyun(char *pubtopic,char *fuc,float data,uint8_t flag)
//{
//    uint8_t ret;
//    char cmd[200];
//    if(flag==1)
//		{
//      sprintf(cmd, "AT+MQTTPUB=0,\"%s\",\"{\\\"params\\\":{\\\"%s\\\":\%4.1f}}\",1,0",pubtopic,fuc,data);
//		}
//		else if(flag==0)
//		{
//			sprintf(cmd, "AT+MQTTPUB=0,\"%s\",\"{\\\"params\\\":{\\\"%s\\\":\%4.0f}}\",1,0",pubtopic,fuc,data);
//		}
//	  ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
//    if (ret == ATK_MW8266D_EOK)
//    {
//        return ATK_MW8266D_EOK;
//    }
//    else
//    {
//        return ATK_MW8266D_ERROR;
//    }
//}

uint8_t atk_mw8266d_send_data_aliyun(char *pubtopic,char *fuc,float data,uint8_t flag)
{
    uint8_t ret;
    char cmd[512];
    if(flag==1)
		{
      sprintf(cmd, "AT+MQTTPUB=0,\"%s\",\"{\\\"params\\\":{\\\"%s\\\":\%4.1f}}\",1,0",pubtopic,fuc,data);
		}
		else if(flag==0)
		{
			sprintf(cmd, "AT+MQTTPUB=0,\"%s\",\"{\\\"params\\\":{\\\"%s\\\":\%4.0f}}\",1,0",pubtopic,fuc,data);
		}
	  ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

//{"params":{"temperature":20.8,"LEDSwitch":1,"Humidity":58.8}}


// 只需要传入完整的 json 字符串即可
//uint8_t atk_mw8266d_send_json_aliyun(char *pubtopic, const char *json_payload)
//{
//    char cmd[512];
//    
//    // 安全地拼接 AT 指令
//    snprintf(cmd, sizeof(cmd), "AT+MQTTPUB=0,\"%s\",\"%s\",1,0", pubtopic, json_payload);
//    
//    // 串口发送并等待回复
//    if (atk_mw8266d_send_at_cmd(cmd, "OK", 5000) == ATK_MW8266D_EOK)
//    {
//        return ATK_MW8266D_EOK;
//    }
//    return ATK_MW8266D_ERROR;
//}


//	void sendData(float Temp_Value,float Humi_Value,uint16_t Co2,uint16_t  Light_Value,uint16_t  Soil_Value,uint8_t Auto_flag,uint8_t Fan_flag,uint8_t Led_flag,uint8_t water_pump_flag,uint8_t Servo_flag){
//	 char json[512] = {0};
//	 
// sprintf(json,
//    "{\\\"params\\\":{\\\"temperature\\\":%.1f\\,\\\"Humidity\\\":%.1f\\,\\\"co2\\\":%d\\,\\\"soilHumidity\\\":%d\\,\\\"mlux\\\":%d\\,\\\"auto\\\":%d\\,\\\"waterpump\\\":%d\\,\\\"fan\\\":%d\\,\\\"LEDSwitch\\\":%d\\,\\\"servo\\\":%d}}",
//      Temp_Value,Humi_Value,Co2,Soil_Value,Light_Value,Auto_flag,water_pump_flag,Fan_flag,Led_flag,Servo_flag);
//      atk_mw8266d_send_json_aliyun(MQTT_PUBTOPIC, json);
//}



/**
 * 发送JSON数据到阿里云
 */
uint8_t atk_mw8266d_send_json_aliyun(char *pubtopic, const char *json_payload)
{
    char cmd[256];
    
    // 参数检查
    if (pubtopic == NULL || json_payload == NULL) {
        return ATK_MW8266D_ERROR;
    }
    
    // 使用snprintf防止缓冲区溢出
     snprintf(cmd, sizeof(cmd), "AT+MQTTPUB=0,\"%s\",\"%s\",1,0", pubtopic, json_payload);
    
		atk_mw8266d_uart_printf("%s\r\n", cmd);
}

/**
 * 发送传感器数据到阿里云
 */

volatile uint8_t mqtt_busy = 0;

void sendData(float Temp_Value, float Humi_Value, uint16_t Co2, uint16_t Light_Value, 
              uint16_t Soil_Value, uint8_t Auto_flag, uint8_t Fan_flag, uint8_t Led_flag, 
              uint8_t water_pump_flag, uint8_t Servo_flag)
{
		mqtt_busy = 1;
    char json[256] = {0};
    
    // 使用snprintf构建JSON字符串，修复转义问题
    snprintf(json, sizeof(json),
        "{\\\"params\\\":{\\\"temperature\\\":%.1f\\,\\\"Humidity\\\":%.1f\\,\\\"co2\\\":%d\\,\\\"soilHumidity\\\":%d\\,\\\"mlux\\\":%d\\,\\\"auto\\\":%d\\,\\\"waterpump\\\":%d\\,\\\"fan\\\":%d\\,\\\"LEDSwitch\\\":%d\\,\\\"servo\\\":%d}}",
        Temp_Value, Humi_Value, Co2, Soil_Value, Light_Value, 
        Auto_flag, water_pump_flag, Fan_flag, Led_flag, Servo_flag);
    
    // 发送数据到阿里云
    atk_mw8266d_send_json_aliyun(MQTT_PUBTOPIC, json);  // 替换为实际的发布主题
    

		mqtt_busy = 0;
}




