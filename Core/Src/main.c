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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "fonts.h"
#include "ssd1306.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_tim.h"
#include <stdint.h>
#include <stdio.h>
#include <sys/_intsup.h>
#include "dht11.h"
#include "OLED.h"
#include "OLED_Fonts.h"
#include "OLED_Icons.h"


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
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;

/* USER CODE END PV */

/* USER CODE BEGIN PV */
DHT11_t dht11; 
char buffer[32];

volatile uint8_t system_running = 0;      // Флаг работы программы
volatile uint8_t btn_on_pressed = 0;      // Флаг нажатия ON
volatile uint8_t btn_off_pressed = 0;     // Флаг нажатия OFF
uint32_t last_btn_check = 0;              // Для антидребезга
#define BTN_DEBOUNCE_DELAY 50             // Задержка антидребезга (мс)

void Button_Check(void) {
    uint32_t current_time = HAL_GetTick();

   if (current_time - last_btn_check >= BTN_DEBOUNCE_DELAY)
    {
        last_btn_check = current_time;
        
        // Кнопка ON (PBx) - активный уровень HIGH (подтяжка down)
        if (HAL_GPIO_ReadPin(GPIOB, ON_Pin) == GPIO_PIN_SET)
        {
            HAL_Delay(20); // Дополнительная защита от дребезга
            if (HAL_GPIO_ReadPin(GPIOB, ON_Pin) == GPIO_PIN_SET)
            {
                btn_on_pressed = 1;
                system_running = 1; // Запуск программы
            }
        }
        
        // Кнопка OFF (PBx) - активный уровень HIGH
        if (HAL_GPIO_ReadPin(GPIOB, OFF_Pin) == GPIO_PIN_SET)
        {
            HAL_Delay(20);
            if (HAL_GPIO_ReadPin(GPIOB, OFF_Pin) == GPIO_PIN_SET)
            {
                btn_off_pressed = 1;
                system_running = 0; // Остановка программы
            }
        }
    }
}

void Servo_angel(uint16_t angel) {
  if (angel > 180) {
    angel = 180;
  }

   uint16_t pulse = 1000 + (angel * 1000 / 180);

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse);
}
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM1_Init(void);
/* USER CODE BEGIN PFP */


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */


/* USER CODE BEGIN 0 */

// Функция чтения и отображения данных с DHT11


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
  MX_TIM2_Init();
  MX_TIM1_Init();
  
  /* USER CODE BEGIN 2 */
   DHT11_Begin(&dht11, GPIOA, GPIO_PIN_1, &htim1);
  //static DHT_sensor livingRoom = {GPIOA, GPIO_PIN_1, DHT11, GPIO_NOPULL};

  
  
  // Первый вывод на экран (приветствие)


  
  // Инициализация OLED
  SSD1306_Init();
  
  // Приветственный экран



  /*char snum [ 5 ] ;

  SSD1306_GotoXY ( 0 , 0 ) ; 
  SSD1306_Puts ( " NIZAR " ,  & Font_11x18 ,  1 ) ; 
  SSD1306_GotoXY ( 0 ,  30 ) ; 
  SSD1306_Puts ( " MOHIDEEN " ,  & Font_11x18 ,  1 ) ; 
  SSD1306_UpdateScreen ( ) ; 
  HAL_Delay ( 1000 ) ;

  SSD1306_ScrollRight ( 0 , 7 ) ; 
  HAL_Delay ( 3000 ) ; 
  SSD1306_ScrollLeft ( 0 , 7 ) ; 
  HAL_Delay ( 3000 ) ; 
  SSD1306_Stopscroll ( ) ; 
  SSD1306_Clear ( ) ; 
  SSD1306_GotoXY ( 35 , 0 ) ; 
  SSD1306_Puts ( " SCORE " ,  & Font_11x18 ,  1 ) ;*/
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  /*char buffer[16];
  char msg[32];
  uint32_t last_read = 0;*/

  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);

  while (1)
  {

    Button_Check();
   
    if(system_running) {

    
    if (DHT11_Read(&dht11) == DHT11_OK) {
    int temp = (int)dht11.temperature;
    int hum  = (int)dht11.humidity;

    if ( hum > 60) {
        Servo_angel(20);
    } else if (hum < 30) {
      Servo_angel(145);
    } else {
      Servo_angel(90);
    }

      sprintf(buffer, "Temp: %d C", temp);
      SSD1306_GotoXY(0, 0);
      SSD1306_Puts(buffer, &Font_11x18, 1);
      sprintf(buffer, "Hum : %d %%", hum);
      SSD1306_GotoXY(0, 20); // Смещение по Y, чтобы не наезало
      SSD1306_Puts(buffer, &Font_11x18, 1);
      
       SSD1306_GotoXY(0, 40);
        if (hum > 60) SSD1306_Puts(">>> HIGH", &Font_7x10, 1);
        else if (hum < 30) SSD1306_Puts("<<< LOW", &Font_7x10, 1);
        else SSD1306_Puts("= OK", &Font_7x10, 1);
     
    } else {
      SSD1306_GotoXY(0, 0);
      SSD1306_Puts("DHT11 Error!", &Font_11x18, 1);
      
      // Очистка второй строки от старых данных
      SSD1306_GotoXY(0, 20);
      SSD1306_Puts("            ", &Font_11x18, 1); 
    }
     SSD1306_UpdateScreen();

    HAL_Delay(1000);
    

    SSD1306_Clear();
    } else {

      Servo_angel(90);

       SSD1306_Clear();
      SSD1306_GotoXY(0, 0);
      SSD1306_Puts("PAUSED", &Font_11x18, SSD1306_COLOR_WHITE);
      SSD1306_GotoXY(0, 25);
      SSD1306_Puts("Press ON", &Font_11x18, SSD1306_COLOR_WHITE);
      SSD1306_UpdateScreen();
      
      // Небольшая задержка, но не блокирующая надолго
      HAL_Delay(200);
    }

   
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
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 71;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 72-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 2000-1;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : DHT11_Pin */
  GPIO_InitStruct.Pin = DHT11_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(DHT11_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : ON_Pin OFF_Pin */
  GPIO_InitStruct.Pin = ON_Pin|OFF_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
