/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "iwdg.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "HX711.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
		void DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk; // 使能DWT模块
    DWT->CYCCNT = 0;                                // 清零循环计数器
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;            // 启动循环计数器
}
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
	extern	volatile uint8_t tim2_flag; // 定时中断标志位
	extern  volatile uint8_t lock; // 磁搅拌控制标志位
	
	int value;
	float weight;
	int32_t reset = 8505427;
	int32_t reset_sum =0;

	float Weights=500;  
	int32_t Weights_500=231872;  //500g 
	long total_adc_sum = 0;
  float adc_fine = 0;
	
	int levelSensor1 = 0;
	int levelSensor2 = 0;

	float Temp = 0;
	uint8_t tempKey = 0;
	typedef enum{
	 match200ML = 12,
   match400ML = 24
	}MatchMode;
	MatchMode matchMode = match400ML;
	
	typedef enum{
	 match1_4 = 2,
   match1_2 = 1
	}MatchData;
	MatchData matchData = match1_2;
	
	uint8_t keyNum  = 0;

	SoftTimer BwaterF;				// 水泵标志位
	SoftTimer SwaterF;				// 水泵标志位
	SoftTimer motorF ;			// 电机震动标志位
	SoftTimer MagneticC_flag; // 磁搅拌控制标志位
	SoftTimer overTime;			// 推粉超时标志位
	SoftTimer waterContent; //水壶15s加水
	
	uint8_t milkPowderF = 0;// 推粉标志位
	uint8_t milkMotorFState = 0;// 电机震动标志位
	uint8_t BwaterFState = 0;// 水泵标志位
	uint8_t SwaterFState = 0;// 水泵标志位
	uint8_t MagneticC_flagState= 0;// 磁搅拌控制标志位
	
	uint8_t waterLock = 0;
	uint8_t milkLock =0; //冲奶锁
	uint8_t waterSignal = 0;
	uint8_t buzzerLock =0; 
	uint8_t autoWork =0;
	uint8_t working	= 0;
	float lastWeight = 0;
	uint8_t closeBuzzerF = 0;
	uint8_t sysErrorAlarm = 0;    // 【新增】系统级故障报警标志位
		
	 // 定义在 main 函数开头，或者写成 static 变量
	static uint32_t tick_levelSensor1 = 0;
	static uint32_t tick_levelSensor2 = 0;
	const uint32_t DEBOUNCE_TIME_MS = 50; // 消抖时间设为 50 毫秒（可根据水波晃动情况适当增大到 100）
	
	int raw_levelSensor1 = 0;
	int raw_levelSensor2 = 0;
	
			 
		uint8_t smallVibration_F_B = 0;
 		uint8_t smallVibration_F_E = 0;
		SoftTimer	smallVibration;
		SoftTimer	needSmallVibration;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_USART1_UART_Init();
  MX_IWDG_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
	DWT_Init();
	printf("RESET\r\n");

	if (HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_values, ADC_BUFFER_SIZE) != HAL_OK)
  {
    // 启动失败，处理错误
    Error_Handler();
  }
	  HAL_TIM_Base_Start_IT(&htim2);  //开启定时器2
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)  
  {	
	 /***********************称重********************************/
		value = HX711_GetData();
		weight=(float)(value-reset)*Weights/(float)(Weights_500);
//		printf("重量: %.1f\r\n",weight);
//		printf("value: %d\r\n",value);
//		printf("reset: %d\r\n",reset);
		/***********************称重*******************************/  //√
	
		
		/*************** 水位与水壶自动加水处理 ********************/
        levelSensor1 = HAL_GPIO_ReadPin(LevelSensor2_GPIO_Port, LevelSensor2_Pin); //奶瓶水位传感器 PB9
        levelSensor2 = HAL_GPIO_ReadPin(LevelSensor1_GPIO_Port, LevelSensor1_Pin); //水壶水位传感器 PB8
        // 1. 读取当前瞬间的引脚电平
				raw_levelSensor1 = HAL_GPIO_ReadPin(LevelSensor2_GPIO_Port, LevelSensor2_Pin); 
				raw_levelSensor2 = HAL_GPIO_ReadPin(LevelSensor1_GPIO_Port, LevelSensor1_Pin); 

				// 2. 奶瓶水位消抖核心逻辑
				if (raw_levelSensor1 != levelSensor1) {
				// 发现状态不一致，查看“秒表”是否已经走过了设定的消抖时间 (50ms)
				if ((HAL_GetTick() - tick_levelSensor1) >= DEBOUNCE_TIME_MS) {
					levelSensor1 = raw_levelSensor1; // 持续了足够长的时间，确认状态真的改变了
							}
					} else {
					// 状态一致（或者水波纹晃了一下又回去了），不断重置“秒表”
						tick_levelSensor1 = HAL_GetTick(); 
						}
					// 3. 水壶水位消抖核心逻辑
				if (raw_levelSensor2 != levelSensor2) {
					if ((HAL_GetTick() - tick_levelSensor2) >= DEBOUNCE_TIME_MS) {
					levelSensor2 = raw_levelSensor2; 
							}
					} else {
				tick_levelSensor2 = HAL_GetTick(); 
				}

//				printf("奶瓶水位：%d \r\n",levelSensor1); 
//				printf("水壶水位：%d \r\n",levelSensor2); 
        // 【修正】水壶自动加水：满了立刻停，超时强制停   //加至液位时自动停止
				
				
        if(buzzerLock == 0 && levelSensor2 == 1){
            HAL_GPIO_WritePin(WaterPump2_GPIO_Port, WaterPump2_Pin, GPIO_PIN_RESET); // 水壶加水 
            printf("水壶开始加水...\r\n"); 
            waterLock = 1;
            SoftTimer_Start(&waterContent, 60000); // 60秒加水保护
            waterSignal = 1;
            buzzerLock = 1; 
        }
        else if(buzzerLock == 1) { // 正在加水状态下
             if (levelSensor2 == 0) { // 水加满了，立刻停止
                HAL_GPIO_WritePin(WaterPump2_GPIO_Port, WaterPump2_Pin, GPIO_PIN_SET);
                printf("水壶加水完成\r\n");
                waterLock = 0;
                buzzerLock = 0; // 解除锁定
                waterSignal = 0;
             } 
        else if (waterSignal == 1 && SoftTimer_IsExpired(&waterContent) == 1) {
               // 60秒超时了水还没满，强制停止（可能缺水了）
               HAL_GPIO_WritePin(WaterPump2_GPIO_Port, WaterPump2_Pin, GPIO_PIN_SET);
               printf("水壶加水超时报警！\r\n");
							 HAL_GPIO_WritePin(Buzzer1_GPIO_Port, Buzzer1_Pin, GPIO_PIN_SET); // 可以响蜂鸣器报警
               waterSignal = 0;
            }
        } 
        if(levelSensor2 == 0&&sysErrorAlarm == 0){ // 安全保障，只要水满了就关蜂鸣器 且无其他情况
            HAL_GPIO_WritePin(Buzzer1_GPIO_Port, Buzzer1_Pin, GPIO_PIN_RESET);
        }
				
				tempKey = Key_Debounce_NonBlocking();
				if(tempKey != 0) {
						keyNum = tempKey; // 只有在真正有按键按下时，才更新 keyNum
				}
				/****************** 奶瓶没奶处理************************/
				if(levelSensor1 == 1 && autoWork == 0 && milkLock == 0 && waterLock == 0&&working == 0){  
            autoWork = 1;
            keyNum = 3; // 注入信号，模拟按下第三个按键启动冲奶
            printf("检测到奶瓶缺水，自动启动冲奶\r\n");
        }
        // 当传感器检测到奶瓶有水（或者奶瓶被拿走传感器复位）时，清除 autoWork，允许下一轮触发
        if (levelSensor1 == 0) {
            autoWork = 0; 
        }
			/********************* 奶瓶没奶处理************************/
				
      /************** 水位与水壶自动加水处理 ********************/
				
				
				
			/**************** NTC温度处理 ****************************/
			if(adc_conversion_complete){ // ADC数据处理函数
			// 修正：直接对100个数据进行平均，避免变量覆盖浪费算力
			for(int i = 0; i < 100; i++){
				total_adc_sum += adc_values[i];
			}
			adc_fine = (float)total_adc_sum / 100.0f;
			total_adc_sum = 0;
		// printf("ADC Value: %.1f\r\n", adc_fine);
			adc_conversion_complete = 0; // 记得清除标志位(如果这是中断传出的标志)
		}
		Temp = adc_to_temp(adc_fine);
		// printf("温度为 %.1f\r\n", Temp); 
		if(levelSensor2 == 0&&Temp <= 30){
			HAL_GPIO_WritePin(RelayCR_GPIO_Port, RelayCR_Pin, GPIO_PIN_RESET); //打开继电器加热
			HAL_GPIO_WritePin(LED6_GPIO_Port, LED6_Pin, GPIO_PIN_SET);
			milkLock = 1; // 温度不达标，锁定冲奶
		}
		else if(levelSensor2 == 0&&Temp > 30&&Temp <= 32){
		milkLock = 0;
		}
		else if(Temp > 32){ //实际需要加热到45摄氏度
			HAL_GPIO_WritePin(RelayCR_GPIO_Port, RelayCR_Pin, GPIO_PIN_SET);   //关闭加热
			HAL_GPIO_WritePin(LED6_GPIO_Port, LED6_Pin, GPIO_PIN_RESET);       //温度合适可冲奶
			milkLock = 0; // 解除锁定
		}
		if(levelSensor2 == 1){
			HAL_GPIO_WritePin(RelayCR_GPIO_Port, RelayCR_Pin, GPIO_PIN_SET);  //当水壶中水不够关闭加热 防止干烧
		}
		/********************* NTC温度处理 ***************************/  //√
		

		/**********************按键判断******************************/
		if(keyNum == 1){
			if(matchMode == match200ML){  //奶瓶中奶的含量 
			matchMode = match400ML; 
			HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
			HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
			printf("400ML \r\n");
			}else {
			matchMode = match200ML; 
			HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
			HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);	
			printf("200ML \r\n");
			}
			keyNum = 0;
			
		  }else if(keyNum == 2){				//奶瓶中的配比
			if(matchData == match1_4){
			matchData = match1_2;
			HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);
			HAL_GPIO_TogglePin(LED4_GPIO_Port, LED4_Pin);	
			printf("1:2 \r\n");
			}else{
			matchData = match1_4;
			HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);
			HAL_GPIO_TogglePin(LED4_GPIO_Port, LED4_Pin);	
			printf("1:4 \r\n");				
			}
			keyNum = 0;
			
			}else if(milkLock == 0&&waterLock == 0&&working == 0&&keyNum == 3){ 
//			}else if(keyNum == 3){  			
			printf("我在启动 \r\n");				

			HAL_GPIO_WritePin(LED5_GPIO_Port, LED5_Pin,GPIO_PIN_RESET);//启动灯开启
			HAL_GPIO_WritePin(VibrationMotor_GPIO_Port, VibrationMotor_Pin, GPIO_PIN_RESET); 		//Stage1: 震动两秒			

			printf("我在震动 \r\n");	
			SoftTimer_Start(&motorF, 6000);		//震动6秒
			BwaterFState = 1;
			lock = 1;
			working =1;
			keyNum = 0;	
				
			}else if(keyNum == 4){
			printf("去皮按键\r\n");
			sysErrorAlarm = 0; // 【新增】清除故障报警状态，允许后续关闭蜂鸣器

			HAL_GPIO_WritePin(VibrationMotor_GPIO_Port, VibrationMotor_Pin,GPIO_PIN_SET);	//马达
			HAL_GPIO_WritePin(MilkeMotor_GPIO_Port, MilkeMotor_Pin, GPIO_PIN_SET); 
			HAL_GPIO_WritePin(WaterPump1_GPIO_Port, WaterPump1_Pin,GPIO_PIN_SET);		//水泵1为奶瓶水泵
			HAL_GPIO_WritePin(MagneticC_GPIO_Port, MagneticC_Pin, GPIO_PIN_SET);
				
			BwaterFState = 0;
      milkPowderF = 0;
      milkMotorFState = 0;
      SwaterFState = 0;
      MagneticC_flagState = 0;
      autoWork = 0;
			
			reset_sum = 0;
			for(int i = 0;i<5;i++){
			reset_sum= HX711_GetData()+reset_sum; //去皮
				}
			reset = (float)reset_sum/5.0f;
			keyNum = 0;	
		 }	
		/**********************按键判断******************************/
		 
		 /**********************按键处理******************************/
		 if(BwaterFState == 1&&SoftTimer_IsExpired(&motorF)==1){  //标志位置1且到时间
			HAL_GPIO_WritePin(VibrationMotor_GPIO_Port, VibrationMotor_Pin,GPIO_PIN_SET);	//马达	
			HAL_GPIO_WritePin(WaterPump1_GPIO_Port, WaterPump1_Pin,GPIO_PIN_RESET);	 // 水泵
			SoftTimer_Start(&BwaterF, matchMode*1000);
			BwaterFState = 0;
			milkPowderF = 1;//Stage2: 大冲水		
			printf("我在大冲水 \r\n"); 
			} 

		if(milkPowderF == 1&&SoftTimer_IsExpired(&BwaterF)==1){ //Stage3: 推粉
			HAL_GPIO_WritePin(WaterPump1_GPIO_Port, WaterPump1_Pin,GPIO_PIN_SET);				
			HAL_GPIO_WritePin(MilkeMotor_GPIO_Port, MilkeMotor_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(MagneticC_GPIO_Port, MagneticC_Pin, GPIO_PIN_RESET);		//Stage4: 奶瓶搅拌
			lastWeight = weight;
			milkPowderF = 0;
			smallVibration_F_B = 1;
			milkMotorFState = 1;
			printf("lastWeight: %.1f \r\n",lastWeight);
			printf("我在推粉 \r\n"); 
			SoftTimer_Start(&overTime, 120000); //推粉循环过程共计两分钟 超过后报警
			SoftTimer_Start(&needSmallVibration,5000); //开启小振动计时
		 }
	
		if(smallVibration_F_B == 1&&SoftTimer_IsExpired(&needSmallVibration)==1){ 
			HAL_GPIO_WritePin(VibrationMotor_GPIO_Port, VibrationMotor_Pin, GPIO_PIN_RESET); 
			HAL_GPIO_WritePin(MilkeMotor_GPIO_Port, MilkeMotor_Pin, GPIO_PIN_SET);
			milkMotorFState = 0;
			smallVibration_F_E = 1;
			smallVibration_F_B = 0;
			printf("我在小振动 \r\n"); 
			SoftTimer_Start(&smallVibration,3000); 
		}
		
			if(smallVibration_F_E == 1&&SoftTimer_IsExpired(&smallVibration)==1){ 
			HAL_GPIO_WritePin(VibrationMotor_GPIO_Port, VibrationMotor_Pin, GPIO_PIN_SET); 
			HAL_GPIO_WritePin(MilkeMotor_GPIO_Port, MilkeMotor_Pin, GPIO_PIN_RESET); //重新推粉
			milkMotorFState = 1;
			smallVibration_F_B = 1;
			smallVibration_F_E = 0;
			printf("小振动结束 开始称量\r\n");
			printf("Weight: %.1f \r\n",weight);
			SoftTimer_Start(&needSmallVibration,5000); 
		 }
		 
		if(milkMotorFState == 1){ 
		if(milkMotorFState == 1&&SoftTimer_IsExpired(&overTime)==1){
			 	HAL_GPIO_WritePin(Buzzer1_GPIO_Port, Buzzer1_Pin, GPIO_PIN_SET); // 推粉超时报警
				HAL_GPIO_WritePin(MilkeMotor_GPIO_Port, MilkeMotor_Pin, GPIO_PIN_SET);
				HAL_GPIO_WritePin(VibrationMotor_GPIO_Port, VibrationMotor_Pin, GPIO_PIN_SET);
				HAL_GPIO_WritePin(MagneticC_GPIO_Port, MagneticC_Pin, GPIO_PIN_SET);
				milkMotorFState = 0; //提前终止冲奶
				sysErrorAlarm = 1;
				lock = 0;
				tim2_flag = 0;
				MagneticC_flagState = 0;
				autoWork = 0;
				working =0;
				smallVibration_F_B = 0;
				smallVibration_F_E = 0;
				printf("超时报警\r\n");
			}else{				 
		// 计算目标重量
			float target_weight = ((float)matchMode *2.5f) / (float)matchData;    //设定奶粉克数
		// 1. 判断单次读取是否达标
			if(fabs(lastWeight - weight) >= target_weight) { 
			HAL_GPIO_WritePin(MilkeMotor_GPIO_Port, MilkeMotor_Pin, GPIO_PIN_SET);  // 关闭奶粉推动
			HAL_GPIO_WritePin(WaterPump1_GPIO_Port, WaterPump1_Pin, GPIO_PIN_RESET); // 启动小冲水
			HAL_GPIO_WritePin(VibrationMotor_GPIO_Port, VibrationMotor_Pin, GPIO_PIN_SET);
			lastWeight = 0;	
			smallVibration_F_B = 0;
			smallVibration_F_E = 0; //终止进入小震动
			SoftTimer_Start(&SwaterF, 5000);
			milkMotorFState = 0;
			SwaterFState = 1; 		
			printf("我在小冲水 \r\n");
		  }
		}	
  } 
			if(SwaterFState == 1&&SoftTimer_IsExpired(&SwaterF)==1){  //冲水
			HAL_GPIO_WritePin(WaterPump1_GPIO_Port, WaterPump1_Pin,GPIO_PIN_SET);		//水泵1为奶瓶水泵
			HAL_GPIO_WritePin(MagneticC_GPIO_Port, MagneticC_Pin, GPIO_PIN_RESET);		//Stage4: 奶瓶搅拌
			SoftTimer_Start(&MagneticC_flag, 4000);
			SwaterFState = 0;
			MagneticC_flagState= 1;
			printf("我在搅拌 \r\n");
			}
			
			if(MagneticC_flagState == 1&&SoftTimer_IsExpired(&MagneticC_flag)==1){
			HAL_GPIO_WritePin(MagneticC_GPIO_Port, MagneticC_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(LED5_GPIO_Port, LED5_Pin,GPIO_PIN_SET);//启动灯关闭
			lock = 0;
			MagneticC_flagState = 0;
			autoWork = 0;
			working =0; 
			printf("完成\r\n");
			}
			/**********************按键处理******************************/
			
			
			if(closeBuzzerF == 1){
			HAL_GPIO_WritePin(Buzzer1_GPIO_Port, Buzzer1_Pin, GPIO_PIN_RESET); // 关闭蜂鸣器
			}
			AutoMagneticC();//三分钟自动搅拌
			HAL_IWDG_Refresh(&hiwdg);	  //When the watchdog timer exceeds two seconds, it resets

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
