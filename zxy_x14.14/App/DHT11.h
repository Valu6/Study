

#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"                  // Device header
extern uint8_t DHT11_Buff[4];

void dht11_init(void);

uint8_t dht11_read(uint8_t *buf);

#endif

