#include "pcf8574.h"
#include "main.h"

static uint8_t PCF8574_curData = 0xFF; /* 保存PCF8574当前输出状态（上电默认0xFF） */

/******************************************************************************************/
/**
 * @brief  检测pcf8574是否就绪
 * @retval 0：就绪  1：异常
 */
static uint8_t pcf8574_IsReady(void)
{
    // HAL库I2C设备就绪检测，超时50ms
    if (HAL_I2C_IsDeviceReady(&hi2c2, pcf8574_ADDR, 5, 50) == HAL_OK)
        return 0;
    else
        return 1;
}

/******************************************************************************************/
/************************* 数据读写函数 *************************/
/*
 * 初始化pcf8574
 * 返回值：0：初始化成功  1：失败
 */
uint8_t pcf8574_Init(void)
{
    /* 第一步：检测芯片是否在线 */
    if (pcf8574_IsReady() != 0)
        return 1;

    /* 第二步：默认输出高电平（蜂鸣器关闭） */
    if (pcf8574_Write(0xFF) != 0)
        return 1;

    return 0;
}

/*
 * 向pcf8574写入8位数据
 * data: 要写入的IO状态
 * 返回值：0：成功  1：失败
 */
uint8_t pcf8574_Write(uint8_t data)
{
    PCF8574_curData = data;

    /* I2C写入：地址+数据 */
    if (HAL_I2C_Master_Transmit(&hi2c2, pcf8574_ADDR,
            &data, 1, 100)
        == HAL_OK)
        return 0;
    else
        return 1;
}

/*
 * 读取pcf8574当前IO电平
 * data: 接收读取结果
 * 返回值：0：成功  1：失败
 */
uint8_t pcf8574_Read(uint8_t* data)
{
    if (HAL_I2C_Master_Receive(&hi2c2, pcf8574_ADDR | 0x01,
            data, 1, 100)
        == HAL_OK) {
        PCF8574_curData = *data;
        return 0;
    }

    else
        return 1;
}

/******************************************************************************************/
/************************* 蜂鸣器控制函数 *************************/
/* 蜂鸣器响（P0输出低电平） */
void beep_On(void)
{
    PCF8574_curData &= ~BEEP_PIN; /* P0 = 0 */
    pcf8574_Write(PCF8574_curData);
}

/* 蜂鸣器停止（P0输出高电平） */
void beep_Off(void)
{
    PCF8574_curData |= BEEP_PIN; /* P0 = 1 */
    pcf8574_Write(PCF8574_curData);
}

/* 蜂鸣器状态翻转 */
void beep_Toggle(void)
{
    PCF8574_curData ^= BEEP_PIN;
    pcf8574_Write(PCF8574_curData);
}

/******************************************************************************************/
