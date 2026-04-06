#ifndef _pcf8574_H
#define _pcf8574_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h" // CubeMX生成的I2C驱动头文件

/* 宏定义 */
/******************************************************************************************/
/** pcf8574的I2C地址，根据A0、A1、A2引脚的连接情况可能需要调整 pcf8574 器件地址(默认 0x40 写 / 0x41 读，7位地址0x20 */
#define pcf8574_ADDR 0x40

// 蜂鸣器连接引脚：P0
#define BEEP_PIN 0x01 // P0 = bit0

/* 函数声明 */
/******************************************************************************************/

/* 初始化pcf8574，检测芯片是否在线 */
uint8_t pcf8574_Init(void);

/* 向pcf8574写入8位数据 */
uint8_t pcf8574_Write(uint8_t data);

/* 读取pcf8574当前IO状态 */
uint8_t pcf8574_Read(uint8_t* data);

/************************* 蜂鸣器控制函数 *************************/
/* 蜂鸣器响 */
void beep_On(void);

/* 蜂鸣器停 */
void beep_Off(void);

/* 蜂鸣器翻转 */
void beep_Toggle(void);

#ifdef __cplusplus
}
#endif

#endif /* __pcf8574_H__ */
