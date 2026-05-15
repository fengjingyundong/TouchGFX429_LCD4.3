#include "device_if.h"

/* 蜂鸣器响（P0输出低电平） */
void midd_beep_On(void)
{
}

/* 蜂鸣器停止（P0输出高电平） */
void midd_beep_Off(void)
{
}

/* 从底层读取 RTC 日期时间 */
int8_t midd_readRtcDateTime(char *str, uint16_t size)
{
    return 0;
}

/* 从底层读取 RTC 日期时间（用于视图初始化） */
int8_t midd_readRtcDateTime_viewInit(char *str, uint16_t size)
{
    return 0;
}
