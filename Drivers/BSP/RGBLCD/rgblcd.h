#ifndef _LCD_H
#define _LCD_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* 宏定义 */
/******************************************************************************************/
#define RGBLCD_LTDC_ADDR ((uint32_t)0xC0000000)

/* 定义是否使用DMA2D */
#define RGBLCD_USING_DMA2D 1

/* 常用颜色定义 */
#define LCD_WHITE 0xFFFF
#define LCD_BLACK 0x0000
#define LCD_BLUE 0x001F
#define LCD_BRED 0xF81F
#define LCD_GRED 0xFFE0
#define LCD_GBLUE 0x07FF
#define LCD_RED 0xF800
#define LCD_MAGENTA 0xF81F
#define LCD_GREEN 0x07E0
#define LCD_CYAN 0x7FFF
#define LCD_YELLOW 0xFFE0
#define LCD_BROWN 0xBC40
#define LCD_BRRED 0xFC07
#define LCD_GRAY 0x8430

/* 函数声明 */
/******************************************************************************************/

void LTDC_Fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color); /* LTDC填充矩形,DMA2D填充 */

#ifdef __cplusplus
}
#endif

#endif /* __RGB-LCD_H__ */
