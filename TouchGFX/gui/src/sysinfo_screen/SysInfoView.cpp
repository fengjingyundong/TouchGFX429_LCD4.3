#include <gui/sysinfo_screen/SysInfoView.hpp>
#include <touchgfx/Utils.hpp>

SysInfoView::SysInfoView() : sliderValueStartedChangeCallback(this, &SysInfoView::sliderValueStartedChangeCallbackHandler),
                             sliderValueChangedCallback(this, &SysInfoView::sliderValueChangedCallbackHandler),
                             sliderValueConfirmedCallback(this, &SysInfoView::sliderValueConfirmedCallbackHandler)
{
}

void SysInfoView::setupScreen()
{
    SysInfoViewBase::setupScreen();
    slider_lcd.setStartValueCallback(sliderValueStartedChangeCallback);
    slider_lcd.setNewValueCallback(sliderValueChangedCallback);
    slider_lcd.setStopValueCallback(sliderValueConfirmedCallback);
}

void SysInfoView::tearDownScreen()
{
    SysInfoViewBase::tearDownScreen();
}

/* 时间日期 首次刷新 */
void SysInfoView::initTimeDisplay(char *str)
{
    Unicode::strncpy(textArea_dateTimeBuffer, str, TEXTAREA_DATETIME_SIZE);
    textArea_dateTime.invalidate();
}

/* 帧刷新时间函数 */
void SysInfoView::handleTickEvent()
{
    bool updated = false;

    updated = this->presenter->rtc_dateTimeRefresh(textArea_dateTimeBuffer); /* 调用 Presenter 中的函数来处理 RTC 日期时间刷新事件 */
    if (updated)
        textArea_dateTime.invalidate(); /* 刷新日期时间 字符 */
}

void SysInfoView::sliderValueStartedChangeCallbackHandler(const touchgfx::Slider &src, int value)
{
    if (&src == &slider_lcd)
    {
        // execute code whenever the slider starts changing value.
        touchgfx_printf("sliderValueStartedChangeCallbackHandler, value: %d\n", value);
    }
}

void SysInfoView::sliderValueChangedCallbackHandler(const touchgfx::Slider &src, int value)
{
    if (&src == &slider_lcd)
    {
        // execute code whenever the value of the slider changes.
        touchgfx_printf("sliderValueChangedCallbackHandler, value: %d\n", value);
    }
}

void SysInfoView::sliderValueConfirmedCallbackHandler(const touchgfx::Slider &src, int value)
{
    if (&src == &slider_lcd)
    {
        // execute code whenever the slider stops the changing value.
        touchgfx_printf("sliderValueConfirmedCallbackHandler, value: %d\n", value);
    }
}
