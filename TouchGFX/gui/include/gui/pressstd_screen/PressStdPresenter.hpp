#ifndef PRESSSTDPRESENTER_HPP
#define PRESSSTDPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class PressStdView;

class PressStdPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    PressStdPresenter(PressStdView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~PressStdPresenter() {}

private:
    PressStdPresenter();

    PressStdView& view;
};

#endif // PRESSSTDPRESENTER_HPP
