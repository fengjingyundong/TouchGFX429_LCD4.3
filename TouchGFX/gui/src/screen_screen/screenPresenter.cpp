#include <gui/screen_screen/screenView.hpp>
#include <gui/screen_screen/screenPresenter.hpp>

screenPresenter::screenPresenter(screenView& v)
    : view(v)
{
}

void screenPresenter::activate()
{
}

void screenPresenter::deactivate()
{
}

/* btn_ledClicked - pre - model */
void screenPresenter::onLEDButtonClicked()
{
    model->btn_ledClicked();
}

void screenPresenter::btn_beepTouch()
{
    model->btn_beepTouch();
}
void screenPresenter::btn_beepClicked()
{
    model->btn_beepClicked();
}
