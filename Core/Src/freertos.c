/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : freertos.c
 * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app_touchgfx.h"
#include "gpio.h"
#include "rgblcd.h"
#include "sdram.h"
#include "usart.h"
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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for RunLEDTask */
osThreadId_t RunLEDTaskHandle;
const osThreadAttr_t RunLEDTask_attributes = {
  .name = "RunLEDTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void RunLED_Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
    /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
    /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
    /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
    /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of RunLEDTask */
  RunLEDTaskHandle = osThreadNew(RunLED_Task, NULL, &RunLEDTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
 * @brief  Function implementing the defaultTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
    /* Infinite loop */
    printf("Hello World !\r\n");
    MX_TouchGFX_Process();
    // rgb_lcd_init();    /* RGB_LCD 初始化 */
    // fsmc_sdram_test(); /* SDRAM内存测试 */
    for (;;) {
        // LTDC_Fill(0, 0, PIXELS_W - 1, PIXELS_H - 1, LCD_WHITE);
        // osDelay(300);
        // LTDC_Fill(0, 0, PIXELS_W - 1, PIXELS_H - 1, LCD_BLUE);
        // osDelay(300);
        // LTDC_Fill(0, 0, PIXELS_W - 1, PIXELS_H - 1, LCD_GREEN);
        // osDelay(300);
        // LTDC_Fill(0, 0, PIXELS_W - 1, PIXELS_H - 1, LCD_RED);
        osDelay(300);
    }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_RunLED_Task */
/**
 * @brief Function implementing the RunLEDTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_RunLED_Task */
void RunLED_Task(void *argument)
{
  /* USER CODE BEGIN RunLED_Task */
    /* Infinite loop */
    for (;;) {
        RUN_LED(0);
        osDelay(50);
        RUN_LED(1);
        osDelay(50);
        RUN_LED(0);
        osDelay(50);
        RUN_LED(1);
        osDelay(800);
    }
  /* USER CODE END RunLED_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

