#include <gui/main_screen/MainView.hpp>
#include <gui/main_screen/MainPresenter.hpp>
#include <touchgfx/Utils.hpp>

MainPresenter::MainPresenter(MainView& v)
    : view(v)
{

}

void MainPresenter::activate()
{
    bool updated = false;

    updated = model->getRtcDataTime_viewInit(modelDateTimeStr); /* 获取 RTC 日期时间（用于视图初始化） */
    if (updated)
    {
        this->view.initTimeDisplay(modelDateTimeStr); /* 初始化时间显示 */
    }
}

void MainPresenter::deactivate()
{

}

void MainPresenter::btn_beepTouch()
{
    model->btn_beepTouch();
}
void MainPresenter::btn_beepClicked()
{
    model->btn_beepClicked();
}

/* 获取 RTC 日期时间 */
bool MainPresenter::rtc_dateTimeRefresh(touchgfx::Unicode::UnicodeChar *dateTimeBuffer)
{
    bool updated = false;

    updated = model->getRtcDataTime(modelDateTimeStr); /* 获取 RTC 日期时间 */
    if(updated)
    {
        Unicode::strncpy(dateTimeBuffer, modelDateTimeStr, 30);
        return true;
    }
    
    return false;
}
