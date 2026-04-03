#include "rgblcd.h"

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "dma.h"
#include "main.h"
#include "task.h"

#include "gpio.h"

/*************************************************************************/

// LTDC填充矩形,DMA2D填充
//(sx,sy),(ex,ey):填充矩形对角坐标,区域大小为:(ex-sx+1)*(ey-sy+1)
// color:要填充的颜色
// 有时候需要频繁的调用填充函数，所以为了速度，填充函数采用寄存器版本，
// 不过下面有对应的库函数版本的代码。
void LTDC_Fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color)
{
    uint32_t psx, psy, pex, pey; // 以LCD面板为基准的坐标系,不随横竖屏变化而变化
    uint32_t timeout = 0;
    uint16_t offline;
    uint32_t addr;

    psx = sx;
    psy = sy;
    pex = ex;
    pey = ey;

    offline = PIXELS_W - (pex - psx + 1);
    addr = ((uint32_t)(RGBLCD_LTDC_ADDR + (PIXELS_W * psy + psx) * 2));
    __HAL_RCC_DMA2D_CLK_ENABLE();             // 使能DM2D时钟
    DMA2D->CR &= ~(DMA2D_CR_START);           // 先停止DMA2D
    DMA2D->CR = DMA2D_R2M;                    // 寄存器到存储器模式
    DMA2D->OPFCCR = LTDC_PIXEL_FORMAT_RGB565; // 设置颜色格式
    DMA2D->OOR = offline;                     // 设置行偏移

    DMA2D->OMAR = addr;                                     // 输出存储器地址
    DMA2D->NLR = (pey - psy + 1) | ((pex - psx + 1) << 16); // 设定行数寄存器
    DMA2D->OCOLR = color;                                   // 设定输出颜色寄存器
    DMA2D->CR |= DMA2D_CR_START;                            // 启动DMA2D
    while ((DMA2D->ISR & (DMA2D_FLAG_TC)) == 0)             // 等待传输完成
    {
        timeout++;
        if (timeout > 0X1FFFFF)
            break; // 超时退出
    }
    DMA2D->IFCR |= DMA2D_FLAG_TC; // 清除传输完成标志
}
