#ifndef MOTORSSCREENPRESENTER_HPP
#define MOTORSSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <stdint.h>

using namespace touchgfx;

class MotorsScreenView;

class MotorsScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    MotorsScreenPresenter(MotorsScreenView& v);

    virtual void activate();
    virtual void deactivate();

    virtual ~MotorsScreenPresenter() {}

    virtual void onModesReceived(uint8_t part_id, const uint8_t* modes, uint8_t count)override;

private:
    MotorsScreenPresenter();
    MotorsScreenView& view;
};

#endif // MOTORSSCREENPRESENTER_HPP
