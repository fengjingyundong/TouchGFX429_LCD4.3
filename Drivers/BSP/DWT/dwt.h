#ifndef __DWT_H
#define __DWT_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 宏定义 */
/******************************************************************************************/

/* 函数声明 */
/******************************************************************************************/
void DWT_Init(void);             /* DWT 初始化 */
void DWT_Delay_us(uint32_t us);  /* DWT 微秒延时 */
void DWT_Delay100us(void);       /* DWT 微秒延时100us */
void DWT_Delay_ms(uint32_t nms); /* DWT 微秒延时 nms*/

#ifdef __cplusplus
}
#endif

#endif /* __DWT_H */
