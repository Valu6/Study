#ifndef __RELAY_H
#define __RELAY_H

#include "stm32f10x.h"                  // Device header

void Relay_Init(void);
void Relay_ON_W(void);
void Relay_OFF_W(void);

void Relay_ON_F(void);
void Relay_OFF_F(void);

void Relay_ON_l(void);
void Relay_OFF_l(void);
#endif
