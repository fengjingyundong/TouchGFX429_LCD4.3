#include <gui/main_screen/MainView.hpp>

MainView::MainView()
    : btn_beepClickedCallback(this, &MainView::btn_beepClickHandler)
{
}

void MainView::setupScreen()
{
    MainViewBase::setupScreen();
    // 设置 btn_beep 的点击事件回调
    btn_beep.setClickAction(btn_beepClickedCallback);
}

void MainView::tearDownScreen()
{
    MainViewBase::tearDownScreen();
}

/* 时间日期 首次刷新 */
void MainView::initTimeDisplay(char *str)
{
    Unicode::strncpy(textArea_dateTimeBuffer, str, TEXTAREA_DATETIME_SIZE);
    textArea_dateTime.invalidate();
}

/* 帧刷新时间函数 */
void MainView::handleTickEvent()
{
    static uint16_t next = 0;
    static uint32_t temp = 0;
    bool Updated = false;

    Updated = this->presenter->rtc_dateTimeRefresh(textArea_dateTimeBuffer); /* 调用 Presenter 中的函数来处理 RTC 日期时间刷新事件 */
    if (Updated)
        textArea_dateTime.invalidate(); /* 刷新日期时间 字符 */

    if (next >= 10)
    {
        next = 0;
        temp++;

        Unicode::snprintf(textArea_tempertureBuffer, TEXTAREA_TEMPERTURE_SIZE, "%d", temp);
        // textArea1.resizeToCurrentText();
        textArea_temperture.invalidate();
    }
    next++;

    if (temp > 1000)
        temp = 0;
}

void MainView::btn_ledClickCallBack()
{
}

void MainView::btn_beepTouchCallback()
{
    this->presenter->btn_beepTouch(); // 调用 Presenter 中的函数来处理 Beep 按钮触摸事件
}

void MainView::btn_beepClickHandler(const TextButtonStyle<touchgfx::ImageButtonStyle<touchgfx::TouchButtonTrigger> > &btn, const ClickEvent &evt)
{
    if (evt.getType() == touchgfx::ClickEvent::RELEASED)
    {
        this->presenter->btn_beepClicked(); // 调用 Presenter 中的函数来处理 Beep 按钮点击事件
    }
}
