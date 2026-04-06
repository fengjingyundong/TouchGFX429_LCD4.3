#include "device_if.h"

#include "gpio.h"
#include "usart.h"
#include "pcf8574.h"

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
