#include <gui/motorsscreen_screen/MotorsScreenView.hpp>
#include <gui/motorsscreen_screen/MotorsScreenPresenter.hpp>

extern "C" {
    #include "ResponseHandler.h"
}

MotorsScreenPresenter::MotorsScreenPresenter(MotorsScreenView& v)
    : view(v)
{

}

void MotorsScreenPresenter::activate()
{

}

void MotorsScreenPresenter::deactivate()
{

}
void MotorsScreenPresenter::onModesReceived(uint8_t part_id, const uint8_t* modes, uint8_t count)
{
    view.onModesReceived(modes, count, part_id);
}
