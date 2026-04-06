#ifndef __I2C_SOFT_H
#define __I2C_SOFT_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 宏定义 */
/******************************************************************************************/
#define I2C_ACK_TIMEOUT_US 200 /* ACK 等待超时时间，单位微秒 */

/* 函数声明 */
/******************************************************************************************/

void i2c_Init(void);  /* i2c - 初始化 */
void i2c_Start(void); /* i2c - 发送起始信号 */
void i2c_Stop(void);  /* i2c - 发送停止信号 */

uint8_t i2c_softWriteByte(uint8_t byte); /* i2c - 发送一个字节 */
uint8_t i2c_softReadByte(uint8_t ack);   /* i2c - 读取一个字节 */

#ifdef __cplusplus
}
#endif

#endif
