/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : STM32TouchController.cpp
 ******************************************************************************
 * This file was created by TouchGFX Generator 4.26.1. This file is only
 * generated once! Delete this file from your project and re-generate code
 * using STM32CubeMX or change this file manually to update it.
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

/* USER CODE BEGIN STM32TouchController */

#include <STM32TouchController.hpp>
#include "Freertos.h"
#include "task.h"
#include "queue.h"
#include "cmsis_os.h"
#include "usart.h"

#include "gt1151.h"

extern osMessageQueueId_t TouchDataQueueHandle; /* Definitions for TouchDataQueue */

void STM32TouchController::init()
{
    /**
     * Initialize touch controller and driver
     *
     */
}

bool STM32TouchController::sampleTouch(int32_t& x, int32_t& y)
{
    /**
     * By default sampleTouch returns false,
     * return true if a touch has been detected, otherwise false.
     *
     * Coordinates are passed to the caller by reference by x and y.
     *
     * This function is called by the TouchGFX framework.
     * By default sampleTouch is called every tick, this can be adjusted by HAL::setTouchSampleRate(int8_t);
     *
     */

    BaseType_t err;
    StructTouchPoint_t touchPoint;

    if (osKernelGetState() != osKernelRunning) {
        return false;
    }

    err = xQueuePeek((QueueHandle_t)TouchDataQueueHandle, &touchPoint, 0);
    if (err != pdTRUE) {
        return false;
    }

    if (touchPoint.flag == 0x00) {
        return false;
    }

    x = touchPoint.x;
    y = touchPoint.y;
    // printf("sampleTouch: x=%d, y=%d\r\n", x, y);
    return true;
}

/* USER CODE END STM32TouchController */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
