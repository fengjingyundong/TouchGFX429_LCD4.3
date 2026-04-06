#include <gui/screen_screen/screenView.hpp>

#ifndef SIMULATOR
#include "usart.h"
#endif // !SIMULATOR

screenView::screenView() { }

void screenView::setupScreen() { screenViewBase::setupScreen(); }

void screenView::tearDownScreen() { screenViewBase::tearDownScreen(); }

void screenView::handleTickEvent()
{
    static uint16_t next = 0;
    static uint32_t temp = 0;

    if (next >= 1) {
        next = 0;
        temp++;
    }
    next++;

    if (temp > 1000)
        temp = 0;

    Unicode::snprintf(textArea1Buffer, TEXTAREA1_SIZE, "%d", temp);
    // textArea1.resizeToCurrentText();
    textArea1.invalidate();
}

void screenView::handleClickEvent(const touchgfx::ClickEvent& evt)
{
    // 这里可以处理点击事件，或者直接调用基类的实现
    screenViewBase::handleClickEvent(evt); // ← 这句必须保留，否则全屏触摸失效！

    if (btn_beep.getAbsoluteRect().intersect(evt.getX(), evt.getY())) {

        if (evt.getType() == touchgfx::ClickEvent::RELEASED) {
// #ifndef SIMULATOR
            // printf("Beep button clicked!\r\n");
            this->presenter->btn_beepClicked(); // 调用 Presenter 中的函数来处理 Beep 按钮点击事件
// #endif // !SIMULATOR
        }
    }
}

void screenView::btn_ledClickCallBack()
{
    // 在这里写 LED 控制逻辑
    // 例如：点亮LED、切换状态、发送指令等
    this->presenter->onLEDButtonClicked(); // 调用 Presenter 中的函数来处理 LED 按
    // presente->onLEDButtonClicked(); // 调用 Presenter 中的函数来处理 LED 按钮点击事件

    // #ifndef SIMULATOR
    //     printf("LED button clicked!\n");
    // #endif // !SIMULATOR
}

void screenView::btn_repeatClickCallBack()
{
#ifndef SIMULATOR
    printf("Repeat button clicked!\r\n");
#endif // !SIMULATOR
}

void screenView::btn_beepTouchCallback()
{
// #ifndef SIMULATOR
    // printf("Beep button touched!\r\n");
    this->presenter->btn_beepTouch(); // 调用 Presenter 中的函数来处理 Beep 按钮触摸事件
// #endif // !SIMULATOR
}
