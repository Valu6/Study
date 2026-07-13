/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

// 全局或静态变量
static uint32_t keyLastTick = 0;
static uint8_t  keyLastState = 0xFF; // 记录上次稳定按键状态
#define KEY_DEBOUNCE_MS  20          // 消抖时间改为20ms更可靠

uint8_t Key_Debounce_NonBlocking(void) {
    uint8_t currentKey = 0;
    
    // 读取当前原始按键状态（低电平有效）
    if (HAL_GPIO_ReadPin(GPIOB, Key1_Pin) == GPIO_PIN_RESET)      currentKey = 1;
    else if (HAL_GPIO_ReadPin(GPIOB, Key2_Pin) == GPIO_PIN_RESET) currentKey = 2;
    else if (HAL_GPIO_ReadPin(GPIOB, Key3_Pin) == GPIO_PIN_RESET) currentKey = 3;
    else if (HAL_GPIO_ReadPin(GPIOB, Key4_Pin) == GPIO_PIN_RESET) currentKey = 4;
    
    uint32_t now = HAL_GetTick();
    
    // 仅在状态发生变化且超过消抖时间时才更新
    if (currentKey != keyLastState) {
        if ((now - keyLastTick) >= KEY_DEBOUNCE_MS) {
            keyLastState = currentKey;
            keyLastTick = now;
            return currentKey; // 返回新的稳定按键值（仅触发一次）
        }
    }
    
    return 0; // 无新按键事件
}
		
	
/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  	HAL_GPIO_WritePin(HX711_SCK_GPIO_Port, HX711_SCK_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(MagneticC_GPIO_Port, MagneticC_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB, RelayCR_Pin|VibrationMotor_Pin|ElectromagneticValve_Pin|MilkeMotor_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOA, WaterPump1_Pin|WaterPump2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOA, LED1_Pin|LED3_Pin|LED5_Pin|LED6_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, LED2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOA, LED4_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB, Buzzer1_Pin|Buzzer2_Pin, GPIO_PIN_RESET);
  /*Configure GPIO pin Output Level */


  /*Configure GPIO pin Output Level */


  /*Configure GPIO pin Output Level */
  

  /*Configure GPIO pins : LED1_Pin LED2_Pin LED3_Pin LED4_Pin
                           LED5_Pin LED6_Pin MagneticC_Pin WaterPump1_Pin
                           WaterPump2_Pin */
  GPIO_InitStruct.Pin = LED1_Pin|LED2_Pin|LED3_Pin|LED4_Pin
                          |LED5_Pin|LED6_Pin|MagneticC_Pin|WaterPump1_Pin
                          |WaterPump2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : HX711_SCK_Pin RelayCR_Pin VibrationMotor_Pin ElectromagneticValve_Pin
                           MilkeMotor_Pin */
  GPIO_InitStruct.Pin = HX711_SCK_Pin|RelayCR_Pin|VibrationMotor_Pin|ElectromagneticValve_Pin
                          |MilkeMotor_Pin|Buzzer1_Pin|Buzzer2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : HX711_DOUT_Pin LevelSensor1_Pin LevelSensor1B9_Pin */
  GPIO_InitStruct.Pin = LevelSensor1_Pin|LevelSensor2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	GPIO_InitStruct.Pin = HX711_DOUT_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : Key1_Pin Key2_Pin Key3_Pin Key4_Pin */
  GPIO_InitStruct.Pin = Key1_Pin|Key2_Pin|Key3_Pin|Key4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
