#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#include "device_if.h"

Model::Model()
    : modelListener(0)
{
}

void Model::tick()
{
}

void Model::btn_beepTouch()
{
    midd_beep_On(); /* 蜂鸣器响 */
}

void Model::btn_beepClicked()
{

    midd_beep_Off(); /* 蜂鸣器停止 */
}

/* 从中间层获取 RTC 日期时间（用于视图初始化） */
bool Model::getRtcDataTime_viewInit(char *str)
{
    bool updated = false;

    /* 获取 RTC 日期时间 */
    updated = midd_readRtcDateTime_viewInit(str, 30); /* 从底层读取 RTC 日期时间 */
    if (updated)
    {
        return true;
    }
    return false;
}

/* 从中间层获取 RTC 日期时间 */
bool Model::getRtcDataTime(char *str)
{
    bool updated = false;

    /* 获取 RTC 日期时间 */
    updated = midd_readRtcDateTime(str, 30); /* 从底层读取 RTC 日期时间 */
    if (updated)
    {
        return true;
    }
    return false;
}
