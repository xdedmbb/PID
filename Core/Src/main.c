/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
Kalman filter_rp1;
extern int16_t actual;
int target = 0;
uint16_t value1 = 0;
uint16_t value2 = 0;
uint16_t value3 = 0;
uint16_t value4 = 0;
//oled相关
char oled_print_buf[30];
u8g2_t u8g2;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void pidcontrol(float output) {
//    if((int)PID_Target_Get() == 0){
//        Motor_set_PWM(0);
//    }else{
//        Motor_set_PWM((int)output);
//    }
    Motor_set_PWM((int) output);
}

void K1_Action() {
    LED1_TOGGLE();
    target = target + 50;
}

void K2_Action() {
    LED1_TOGGLE();
    target = target - 50;
}

void K3_Action() {
    LED1_TOGGLE();
    target = 0;
}

void K4_Action() {
    LED1_TOGGLE();
}

void Key_init() {
    Key_Register(K1_GPIO_Port, K1_Pin, K1_MASK, K1_Action);
    Key_Register(K2_GPIO_Port, K2_Pin, K2_MASK, K2_Action);
    Key_Register(K3_GPIO_Port, K3_Pin, K3_MASK, K3_Action);
    Key_Register(K4_GPIO_Port, K4_Pin, K4_MASK, K4_Action);
}

void oled_show() {
    u8g2_ClearBuffer(&u8g2);
    sprintf(oled_print_buf, "speed control");
    u8g2_DrawStr(&u8g2, 0, 10, oled_print_buf);
//    sprintf(oled_print_buf, "Target: %d", (int) PID_Target_Get());
    sprintf(oled_print_buf, "RP1: %d", RP_Get_value(1));
    u8g2_DrawStr(&u8g2, 0, 20, oled_print_buf);
//    sprintf(oled_print_buf, "Actual: %d", actual);
    sprintf(oled_print_buf, "Filter: %d", (int)filter_rp1.value.estimate.current);
    u8g2_DrawStr(&u8g2, 0, 30, oled_print_buf);
    sprintf(oled_print_buf, "Output: %d", (int) PID_Output_Get());
    u8g2_DrawStr(&u8g2, 0, 40, oled_print_buf);
    sprintf(oled_print_buf, "kp: %.3f", PID_Parameter_Get().kp);
    u8g2_DrawStr(&u8g2, 80, 20, oled_print_buf);
    sprintf(oled_print_buf, "ki: %.3f", PID_Parameter_Get().ki);
    u8g2_DrawStr(&u8g2, 80, 30, oled_print_buf);
    sprintf(oled_print_buf, "kd: %.3f", PID_Parameter_Get().kd);
    u8g2_DrawStr(&u8g2, 80, 40, oled_print_buf);
    u8g2_UpdateDisplay(&u8g2);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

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
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_ADC2_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
    //DWT init
    HAL_DWT_init();
    //OLED init
    u8g2Init(&u8g2);
    u8g2_SetFont(&u8g2, u8g2_font_wqy12_t_chinese1);//设置字体
    u8g2_ClearBuffer(&u8g2);
    u8g2_UpdateDisplay(&u8g2);
    //RP init
    Kalman_Error_Set(&filter_rp1,4095,100);
    RP_init();
    //Motor init
    Motor_init();
    //Encoder init
    Encoder_init();
    //KEY init
    Key_init();
    //PID init
    PID_Init(0.5, 0.2, 0, pidcontrol);
    //enable timer1 update interrupt
    __HAL_TIM_ENABLE_IT(&htim1, TIM_IT_UPDATE);
    //start timer1
    HAL_TIM_Base_Start_IT(&htim1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    while (1) {
        //使用卡尔曼滤波ADC的采样值 验证卡尔曼滤波算法

//        //旋钮控制 调节pid参数
        RP_Read_block();
        Kalman_calculate(&filter_rp1,(float )RP_Get_value(1));
//        PID_Parameter_Set((float) (RP_Get_value(1) / 4095.0 * 2), (float) (RP_Get_value(2) / 4095.0 * 2),
//                          (float) (RP_Get_value(3) / 4095.0 * 2));
//        PID_Target_Set((float) (RP_Get_value(4) / 4095.0 * 400 - 200));
        //target闭环pid控制 按键控制目标
//        Key_Flag_Action(Key_Flag_Receive());
//        PID_Target_Set((float )target);
        //oled show
        oled_show();
        //serial view
        Uart_FormatSend_unblock(&huart1, "%d,%d,%d\n", (int) PID_Target_Get(), actual, (int) PID_Output_Get());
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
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
    while (1) {
    }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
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

