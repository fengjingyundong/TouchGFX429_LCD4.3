#ifndef SYSINFOVIEW_HPP
#define SYSINFOVIEW_HPP

#include <gui_generated/sysinfo_screen/SysInfoViewBase.hpp>
#include <gui/sysinfo_screen/SysInfoPresenter.hpp>

class SysInfoView : public SysInfoViewBase
{
public:
    SysInfoView();
    virtual ~SysInfoView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void handleTickEvent(); /* 帧刷新时间函数 */

    void initTimeDisplay(char *str); /* 初始化时间显示 */
protected:
    /*
     * Callback Declarations
     */
    touchgfx::Callback<SysInfoView, const touchgfx::Slider &, int> sliderValueStartedChangeCallback;
    touchgfx::Callback<SysInfoView, const touchgfx::Slider &, int> sliderValueChangedCallback;
    touchgfx::Callback<SysInfoView, const touchgfx::Slider &, int> sliderValueConfirmedCallback;

    /*
     * Callback Handler Declarations
     */
    void sliderValueStartedChangeCallbackHandler(const touchgfx::Slider &src, int value);
    void sliderValueChangedCallbackHandler(const touchgfx::Slider &src, int value);
    void sliderValueConfirmedCallbackHandler(const touchgfx::Slider &src, int value);
};

#endif // SYSINFOVIEW_HPP
