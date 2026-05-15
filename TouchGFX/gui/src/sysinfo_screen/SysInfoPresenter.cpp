#include <gui/sysinfo_screen/SysInfoView.hpp>
#include <gui/sysinfo_screen/SysInfoPresenter.hpp>

SysInfoPresenter::SysInfoPresenter(SysInfoView &v)
    : view(v)
{
}

void SysInfoPresenter::activate()
{
    bool updated = false;

    updated = model->getRtcDataTime_viewInit(modelDateTimeStr); /* 获取 RTC 日期时间（用于视图初始化） */
    if(updated)
    {
        this->view.initTimeDisplay(modelDateTimeStr); /* 初始化时间显示 */
    }
}

void SysInfoPresenter::deactivate()
{
}

bool SysInfoPresenter::rtc_dateTimeRefresh(touchgfx::Unicode::UnicodeChar *dateTimeBuffer)
{
    bool updated = false;

    updated = model->getRtcDataTime(modelDateTimeStr); /* 获取 RTC 日期时间 */
    if (updated)
    {
        Unicode::strncpy(dateTimeBuffer, modelDateTimeStr, 30);
        return true;
    }

    return false;
}
