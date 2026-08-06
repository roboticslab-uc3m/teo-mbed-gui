#ifndef MOTORSSCREENVIEW_HPP
#define MOTORSSCREENVIEW_HPP

#include <gui_generated/motorsscreen_screen/MotorsScreenViewBase.hpp>
#include <gui/motorsscreen_screen/MotorsScreenPresenter.hpp>
#include <stdint.h>
#include <touchgfx/Color.hpp>
#include <touchgfx/hal/Types.hpp>
#include <gui/common/Mode.hpp>

enum class StateRobot : uint8_t
{
    Ok = 0,
    Idle = 1,
    Error = 2
};

class MotorsScreenView : public MotorsScreenViewBase
{
public:
    MotorsScreenView();
    virtual ~MotorsScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void GoToHomeCoordinatesRobot();
    virtual void StopRobotMovement();
    virtual void IdleStateRobot();

    void onModesReceived(const uint8_t* modes, uint8_t count, uint8_t part_id);

protected:
    void changeColorRobot(StateRobot state);
    void changeColorPart(uint8_t part_id, StateRobot state);
    touchgfx::colortype getColorCode(uint32_t hexRGB);

private:
    StateRobot computePartState(const uint8_t* modes, uint8_t count);
};

#endif // MOTORSSCREENVIEW_HPP
