#include <gui/motorsscreen_screen/MotorsScreenView.hpp>
#include <gui/motorsscreen_screen/MotorsScreenPresenter.hpp>

extern "C" {
    #include "SerialProtocol.h"
    #include "stm32f7xx_hal.h"
    extern UART_HandleTypeDef huart1;
}

static void sendRequest(uint8_t opCode, uint8_t part_id, uint8_t joint_id, float target, const uint8_t *extra, uint8_t extra_len )
{
	uint8_t Message[FRAME_MAX_SIZE];
	uint16_t length= encodeRequest(Message, opCode, part_id, joint_id, target, request_id++, extra, extra_len);

	if(length > 0)
	{
		HAL_UART_Transmit(&huart1, Message, length, 100);
	}
}

MotorsScreenView::MotorsScreenView()
{
}

void MotorsScreenView::setupScreen()
{
    MotorsScreenViewBase::setupScreen();
    changeColorRobot(StateRobot::Ok);
}

void MotorsScreenView::tearDownScreen()
{
    MotorsScreenViewBase::tearDownScreen();
}

void MotorsScreenView::GoToHomeCoordinatesRobot()
{
	sendRequest(HOME_ROBOT, 0, 0, 0.0f, nullptr, 0);
}
void MotorsScreenView::StopRobotMovement()
{
	sendRequest(STOP_ROBOT, 0, 0, 0.0f, nullptr, 0);
}
void MotorsScreenView::IdleStateRobot()
{
	sendRequest(IDLE_ROBOT, 0, 0, 0.0f, nullptr, 0);
}

//----------------- CAMBIO COLOR ROBOT---------------------
void MotorsScreenView::onModesReceived(const uint8_t* modes, uint8_t count, uint8_t part_id)
{
    StateRobot state = computePartState(modes, count);
    changeColorPart(part_id, state);
}
void MotorsScreenView::changeColorRobot(StateRobot state)
{
    for (uint8_t i = 0; i <= 5; i++)
        changeColorPart(i, state);
}
void MotorsScreenView::changeColorPart(uint8_t part_id, StateRobot state)
{
    touchgfx::colortype color;

	switch (state)
	{
	case StateRobot::Error:
		color = getColorCode(0xE63415);
		break;
	case StateRobot::Idle:
		color = getColorCode(0xFACF23);
		break;
	default:
		color = getColorCode(0x00E60F);
		break;
	}
	switch(part_id)
	{
	case 0:
		circle_headPainter.setColor(color);
		circle_head.invalidate();
		break;
	case 1:
		Boton_Trunk.setBoxWithBorderColors(color, color, color, color);
		Boton_Trunk.invalidate();
		break;
	case 2:
		Boton_LeftArm.setBoxWithBorderColors(color, color, color, color);
		Boton_LeftArm.invalidate();
		break;
	case 3:
		Boton_RightArm.setBoxWithBorderColors(color, color, color, color);
		Boton_RightArm.invalidate();
		break;
	case 4:
		Boton_LeftLeg.setBoxWithBorderColors(color, color, color, color);
		Boton_LeftLeg.invalidate();
		break;
	case 5:
		Boton_RightLeg.setBoxWithBorderColors(color, color, color, color);
		Boton_RightLeg.invalidate();
		break;
	}
}

touchgfx::colortype MotorsScreenView::getColorCode(uint32_t hexRGB)
{
    uint8_t r = (hexRGB >> 16) & 0xFF;
    uint8_t g = (hexRGB >> 8)  & 0xFF;
    uint8_t b = (hexRGB)       & 0xFF;
    return touchgfx::Color::getColorFromRGB(r, g, b);
}

//----------------- QUE PARTE CAMBIA DE COLOR ------------------------
StateRobot MotorsScreenView::computePartState(const uint8_t* modes, uint8_t count)
{
    bool hasIdle  = false;
    bool hasFault = false;

    for (uint8_t i=0; i<count; i++)
    {
        Mode mode = static_cast<Mode>(modes[i]);

        if (mode == Mode::HARDWAREFAULT)
        {
            hasFault = true;
        }
        else if (mode == Mode::IDLE)
        {
            hasIdle = true;
        }
    }

    if (hasFault)
    {
    	return StateRobot::Error;
    }
    if (hasIdle)
    {
    	return StateRobot::Idle;
    }

    return StateRobot::Ok;
}
