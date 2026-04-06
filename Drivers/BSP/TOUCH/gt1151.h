#ifndef __GT1511_H
#define __GT1511_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 宏定义 */
/******************************************************************************************/

#define TOUCH_IIC_ADDR_W 0x28 /* GT1151 I2C 写入地址 */
#define TOUCH_IIC_ADDR_R 0x29 /* GT1151 I2C 读取地址 */

/* RGB LCD模块触摸部分寄存器定义 */
#define TOUCH_REG_CTRL 0x8040   /* 控制寄存器 */
#define TOUCH_REG_PID 0x8140    /* PID寄存器 */
#define TOUCH_REG_TPINFO 0x814E /* 触摸状态寄存器 */
#define TOUCH_REG_TP1 0x8150    /* 触摸点1数据寄存器 */
#define TOUCH_REG_TP2 0x8158    /* 触摸点2数据寄存器 */
#define TOUCH_REG_TP3 0x8160    /* 触摸点3数据寄存器 */
#define TOUCH_REG_TP4 0x8168    /* 触摸点4数据寄存器 */
#define TOUCH_REG_TP5 0x8170    /* 触摸点5数据寄存器 */

#define TOUCH_TP_MAX 5 /* RGB LCD模块最大触摸点数量 */

/* 触摸状态寄存器掩码 */
#define TPINFO_MASK_STA 0x80
#define TPINFO_MASK_CNT 0x0F

typedef struct
{
    uint8_t flag;  // 触摸状态标志，0x00表示无效值，0x01表示有效值
    uint16_t x;    // 横坐标，0xFFFF表示无效值
    uint16_t y;    // 纵坐标，0xFFFF表示无效值
    uint16_t size; // 触点大小
} StructTouchPoint_t;

/* 函数声明 */
/******************************************************************************************/

uint8_t gt1151_Init(void);                                             /* gt1151 初始化 */
uint8_t gt1151_Scan(StructTouchPoint_t* touchPoint, uint8_t pointNum); /* gt1151 触摸扫描 */

#ifdef __cplusplus
}
#endif

#endif
