#include <gui/screen_screen/screenView.hpp>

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
