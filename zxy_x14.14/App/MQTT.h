
#ifndef __MQTT_H
#define __MQTT_H

#include "stm32f10x.h"                      // Device header
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#define STABLE_TIMES  3                    //等待系统上电后的稳定10 

#define MQTT_WIFI_SSID          "Huawei"
#define MQTT_WIFI_PWD           "123456789z"

#define MQTT_CLIENTID           "k1ovf2B8wQC.AlicloudyDevice|securemode=2\\,signmethod=hmacsha256\\,timestamp=1774967843313|"  

#define MQTT_USARNAME           "AlicloudyDevice&k1ovf2B8wQC"
#define MQTT_PASSWD             "185ff128265e04eaf06c04ee307df1cfca69eb521413f439b70090768b77629f"
#define MQTT_SERVERIP            "AlicloudyDevice.iot-as-mqtt.cn-shanghai.aliyuncs.com"
#define MQTT_PORT                1883
#define MQTT_SUBTOPIC           "/sys/k1ovf2B8wQC/AlicloudyDevice/thing/service/property/set"
#define MQTT_PUBTOPIC           "/sys/k1ovf2B8wQC/AlicloudyDevice/thing/event/property/post"
#define ALIYUN_IP                "ntp1.aliyun.com"  

#define TEMP                    "temperature"
#define HUMI                    "Humidity"
#define LIGHT                   "mlux"
#define PUMP                    "waterpump"
#define FAN                     "fan"
#define LED                     "LEDSwitch"
#define CO2                     "co2"
#define SOIL                    "soilHumidity"
#define AUTO                    "auto"
#define Servo                   "servo"

void Mqtt_Init(void);
uint8_t atk_mw8266d_connect_aliyun(char *aliyun_ip);                                        /* ATK-MW8266D连接连接阿里云域名 */
uint8_t atk_mw8266d_aliyun_usercfg(char *username, char *passwd);                           /* ATK-MW8266D阿里云用户配置 */
uint8_t atk_mw8266d_aliyun_cliendid(char *cliendid);                                        /* ATK-MW8266D阿里云用户ID配置 */
uint8_t atk_mw8266d_connect_aliyun_server(char *server_ip);                                 /* ATK-MW8266D连接阿里云服务器 */
uint8_t atk_mw8266d_aliyun_setsub(char *subtopic);                                          /* ATK-MW8266D阿里云订阅属性设置 */
uint8_t atk_mw8266d_send_data_aliyun(char *pubtopic,char *fuc,float data,uint8_t flag);     /* ATK-MW8266D阿里云上传数据 */
//void atk_mw8266d_upload_allData(uint16_t Co2,uint16_t Soil_Value,uint16_t Light_Value,float Temp_Value,float Humi_Value,uint8_t Auto_flag,uint8_t water_pump_flag,uint8_t Fan_flag,uint8_t Led_flag,uint8_t Servo_flag);
//void LED_Init(void);
uint8_t atk_mw8266d_send_json_aliyun(char *pubtopic, const char *json_payload);
void sendData(float Temp_Value,float Humi_Value,uint16_t Co2,uint16_t  Light_Value,uint16_t  Soil_Value,uint8_t Auto_flag,uint8_t Fan_flag,uint8_t Led_flag,uint8_t water_pump_flag,uint8_t Servo_flag);
#endif
