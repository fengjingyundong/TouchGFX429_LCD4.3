#ifndef MAINVIEW_HPP
#define MAINVIEW_HPP

#include <gui_generated/main_screen/MainViewBase.hpp>
#include <gui/main_screen/MainPresenter.hpp>

class MainView : public MainViewBase
{
public:
    MainView();
    virtual ~MainView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent(); /* 帧刷新时间函数 */

    virtual void btn_ledClickCallBack();
    virtual void btn_beepTouchCallback();

    void btn_beepClickHandler(const TextButtonStyle<touchgfx::ImageButtonStyle<touchgfx::TouchButtonTrigger> > &btn, const ClickEvent &evt);
    void initTimeDisplay(char *str); /* 初始化时间显示 */
    
protected:
private:
    Callback<MainView, const TextButtonStyle<touchgfx::ImageButtonStyle<touchgfx::TouchButtonTrigger> > &, const ClickEvent &> btn_beepClickedCallback;
};

#endif // MAINVIEW_HPP
