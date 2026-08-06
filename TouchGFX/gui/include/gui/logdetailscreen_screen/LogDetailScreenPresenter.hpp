#ifndef LOGDETAILSCREENPRESENTER_HPP
#define LOGDETAILSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class LogDetailScreenView;

class LogDetailScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    LogDetailScreenPresenter(LogDetailScreenView& v);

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

    virtual ~LogDetailScreenPresenter() {}

private:
    LogDetailScreenPresenter();

    LogDetailScreenView& view;
};

#endif // LOGDETAILSCREENPRESENTER_HPP
