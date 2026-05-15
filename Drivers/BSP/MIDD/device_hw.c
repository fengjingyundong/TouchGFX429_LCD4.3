#include "device_if.h"

#include "cmsis_os.h"
#include "main.h"
#include "rtc.h"
#include "gpio.h"
#include "usart.h"
#include "pcf8574.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

extern osMessageQueueId_t RTC_DateTimeQueueHandle; /* Definitions for RTC_DateTimeQueue */

/* RTC 日期时间 */
rtcDateTime_t dateTime;

/* 蜂鸣器响（P0输出低电平） */
void midd_beep_On(void)
{
    beep_On(); /* 蜂鸣器响 */
}

/* 蜂鸣器停止（P0输出高电平） */
void midd_beep_Off(void)
{
    beep_Off(); /* 蜂鸣器停止 */
}

/* 从底层读取 RTC 日期时间（用于视图初始化） */
int8_t midd_readRtcDateTime_viewInit(char *str, uint16_t size)
{
    /* 将 RTC 日期时间转换为字符串 */
    snprintf(str, size, "20%02d/%02d/%02d    %02d:%02d:%02d",
             dateTime.date.Year, dateTime.date.Month, dateTime.date.Date,
             dateTime.time.Hours, dateTime.time.Minutes, dateTime.time.Seconds);

    return pdTRUE;
}

/* 从底层读取 RTC 日期时间 */
int8_t midd_readRtcDateTime(char *str, uint16_t size)
{
    BaseType_t err = pdFALSE;

    /* 从底层读取 RTC 日期时间 */
    err = xQueueReceive((QueueHandle_t)RTC_DateTimeQueueHandle, &dateTime, 0); /* 从消息队列中获取最新的 RTC 日期时间数据 */
    if (err != pdTRUE)
    {
        return pdFALSE; /* 获取失败 */
    }

    /* 将 RTC 日期时间转换为字符串 */
    snprintf(str, size, "20%02d/%02d/%02d    %02d:%02d:%02d",
             dateTime.date.Year, dateTime.date.Month, dateTime.date.Date,
             dateTime.time.Hours, dateTime.time.Minutes, dateTime.time.Seconds);

    return pdTRUE;
}
