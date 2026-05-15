#ifndef __DEVICE_IF_H
#define __DEVICE_IF_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /* 函数声明 */
    /******************************************************************************************/

    /* 蜂鸣器响 */
    void midd_beep_On(void);
    /* 蜂鸣器停 */
    void midd_beep_Off(void);

    int8_t midd_readRtcDateTime(char *str, uint16_t size);          /* 从底层读取 RTC 日期时间 */
    int8_t midd_readRtcDateTime_viewInit(char *str, uint16_t size); /* 从底层读取 RTC 日期时间（用于视图初始化） */

#ifdef __cplusplus
}
#endif

#endif // !__DEVICE_IF_H
