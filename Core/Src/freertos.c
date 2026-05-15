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
#include "tim.h"
#include "gt1151.h"
#include "queue.h"
#include "rgblcd.h"
#include "sdram.h"
#include "usart.h"
#include "rtc.h"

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
/* Definitions for TouchTask */
osThreadId_t TouchTaskHandle;
const osThreadAttr_t TouchTask_attributes = {
  .name = "TouchTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal1,
};
/* Definitions for RTC_DataRefresh */
osThreadId_t RTC_DataRefreshHandle;
const osThreadAttr_t RTC_DataRefresh_attributes = {
  .name = "RTC_DataRefresh",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for TouchDataQueue */
osMessageQueueId_t TouchDataQueueHandle;
const osMessageQueueAttr_t TouchDataQueue_attributes = {
  .name = "TouchDataQueue"
};
/* Definitions for RTC_DateTimeQueue */
osMessageQueueId_t RTC_DateTimeQueueHandle;
const osMessageQueueAttr_t RTC_DateTimeQueue_attributes = {
  .name = "RTC_DateTimeQueue"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void RunLED_Task(void *argument);
void Touch_Task(void *argument);
void RTC_DataRefresh_Task(void *argument);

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

  /* Create the queue(s) */
  /* creation of TouchDataQueue */
  TouchDataQueueHandle = osMessageQueueNew (1, sizeof(StructTouchPoint_t), &TouchDataQueue_attributes);

  /* creation of RTC_DateTimeQueue */
  RTC_DateTimeQueueHandle = osMessageQueueNew (1, sizeof(rtcDateTime_t), &RTC_DateTimeQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
    /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of RunLEDTask */
  RunLEDTaskHandle = osThreadNew(RunLED_Task, NULL, &RunLEDTask_attributes);

  /* creation of TouchTask */
  TouchTaskHandle = osThreadNew(Touch_Task, NULL, &TouchTask_attributes);

  /* creation of RTC_DataRefresh */
  RTC_DataRefreshHandle = osThreadNew(RTC_DataRefresh_Task, NULL, &RTC_DataRefresh_attributes);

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
    // printf("Hello World !\r\n");
    MX_TouchGFX_Process();
    // rgb_lcd_init();    /* RGB_LCD 初始化 */
    // fsmc_sdram_test(); /* SDRAM内存测试 */
    for (;;)
    {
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
    // uint16_t lcd_bl = 199;
    for (;;)
    {
        RUN_LED(0);
        osDelay(50);
        RUN_LED(1);
        osDelay(50);
        RUN_LED(0);
        osDelay(50);
        RUN_LED(1);
        osDelay(800);

        // __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2,
        //                       lcd_bl); /* 调整 PWM 占空比以改变 LCD 背光亮度 */
        // lcd_bl += 100;

        // if (lcd_bl > 1999)
        // {
        //     lcd_bl = 199;
        // }
    }
  /* USER CODE END RunLED_Task */
}

/* USER CODE BEGIN Header_Touch_Task */
/**
 * @brief Function implementing the TouchTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_Touch_Task */
void Touch_Task(void *argument)
{
  /* USER CODE BEGIN Touch_Task */
    /* Infinite loop */
    static StructTouchPoint_t touchPoint[TOUCH_TP_MAX];

    for (;;)
    {

        gt1151_Scan(touchPoint, 1); /* gt1151 触摸扫描 */

        xQueueOverwrite((QueueHandle_t)TouchDataQueueHandle, &touchPoint[0]); /* 将触点数据覆盖到消息队列，确保队列中始终是最新的触点数据
                                                                               */
        // if (touchPoint[0].flag == 0x01) {
        //     printf("Touch detected: x=%d, y=%d, size=%d\r\n", touchPoint[0].x,
        //     touchPoint[0].y, touchPoint[0].size);
        // }
        osDelay(10);
    }
  /* USER CODE END Touch_Task */
}

/* USER CODE BEGIN Header_RTC_DataRefresh_Task */
/**
 * @brief Function implementing the RTC_DataRefresh thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_RTC_DataRefresh_Task */
void RTC_DataRefresh_Task(void *argument)
{
  /* USER CODE BEGIN RTC_DataRefresh_Task */
    /* Infinite loop */
    static rtcDateTime_t dateTime;

    for (;;)
    {
        taskENTER_CRITICAL();
        HAL_RTC_GetTime(&hrtc, &dateTime.time, RTC_FORMAT_BIN); /* 读取 RTC 时间 */
        HAL_RTC_GetDate(&hrtc, &dateTime.date, RTC_FORMAT_BIN); /* 读取 RTC 日期 */
        taskEXIT_CRITICAL();

        // printf("RTC:20%02d/%02d/%02d  %02d:%02d:%02d\r\n",
        //        dateTime.date.Year, dateTime.date.Month, dateTime.date.Date,
        //        dateTime.time.Hours, dateTime.time.Minutes, dateTime.time.Seconds);

        xQueueOverwrite((QueueHandle_t)RTC_DateTimeQueueHandle, &dateTime); /* 将 RTC 日期时间数据覆盖到消息队列，确保队列中始终是最新的日期时间数据
                                                                             */
        osDelay(200);
    }
  /* USER CODE END RTC_DataRefresh_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

