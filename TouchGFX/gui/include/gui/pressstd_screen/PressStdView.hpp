#ifndef PRESSSTDVIEW_HPP
#define PRESSSTDVIEW_HPP

#include <gui_generated/pressstd_screen/PressStdViewBase.hpp>
#include <gui/pressstd_screen/PressStdPresenter.hpp>

class PressStdView : public PressStdViewBase
{
public:
    PressStdView();
    virtual ~PressStdView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // PRESSSTDVIEW_HPP
