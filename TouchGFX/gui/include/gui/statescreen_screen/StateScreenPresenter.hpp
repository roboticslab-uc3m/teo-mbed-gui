#ifndef STATESCREENPRESENTER_HPP
#define STATESCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class StateScreenView;

class StateScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    StateScreenPresenter(StateScreenView& v);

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

    virtual ~StateScreenPresenter() {}

private:
    StateScreenPresenter();

    StateScreenView& view;
};

#endif // STATESCREENPRESENTER_HPP
