#ifndef DEMOSSCREENPRESENTER_HPP
#define DEMOSSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class DemosScreenView;

class DemosScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    DemosScreenPresenter(DemosScreenView& v);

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

    virtual ~DemosScreenPresenter() {}

private:
    DemosScreenPresenter();

    DemosScreenView& view;
};

#endif // DEMOSSCREENPRESENTER_HPP
