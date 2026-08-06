#include <gui/trunkscreen_screen/TrunkScreenView.hpp>
#include <gui/trunkscreen_screen/TrunkScreenPresenter.hpp>
#include <vector>

extern "C" {
    #include "ResponseHandler.h"
}

static const uint8_t PART_ID = 1;
static const uint8_t T_JOINT_COUNT = 2;

TrunkScreenPresenter::TrunkScreenPresenter(TrunkScreenView& v)
    : view(v)
{
    for (uint8_t i=0; i<T_JOINT_COUNT; i++)
    {
    	modeJointTrunk.push_back(Mode::STANDBY);
    }
}
TrunkScreenPresenter::~TrunkScreenPresenter()
{
}

void TrunkScreenPresenter::activate()
{
	pushModesToView();
}
void TrunkScreenPresenter::deactivate()
{
    blinking = false;
    finishedMove = false;
    tickCounter = 0;
    ticksGreen = 0;

    pendingMoveJointId = 0xFF;
    selectedJoint = -1;

    waitingForAck = false;
    ackTimeoutTicks = 0;
}

//------------------- ON TICK ------------------------
void TrunkScreenPresenter::onTick()
{
	if(waitingForAck)
	{
		ackTimeoutTicks++;
		if(ackTimeoutTicks>=MAX_TICKS_ACK)
		{
			waitingForAck = false;
			ackTimeoutTicks = 0;
			pendingMoveJointId = 0xFF;

			blinking = false;
			finishedMove = false;
			tickCounter = 0;
			ticksGreen = 0;

			view.setEncoderBoxColor(0xFFFFFF);
			view.showTimeout();
		}
		return;
	}

	if(ticksGreen>0)
	{
		ticksGreen--;
		if(ticksGreen == 0)
		{
			finishedMove = false;
            view.setEncoderBoxColor(0xFFFFFF);
		}
	}

	if(!blinking) return;

	tickCounter++;

	if(tickCounter % TICKS_BLINKING == 0)
	{
		bool red = ((tickCounter/TICKS_BLINKING) % 2) == 0;
		if(red)
		{
			view.setEncoderBoxColor(0xFF0000);
		}
		else
		{
			view.setEncoderBoxColor(0xFFFFFF);
		}
	}
}

//------------------------- RESPONSES DEL PC--------------------------
void TrunkScreenPresenter::onJointNameReceived(uint8_t part_id, int joint_id, const char* name)
{
	if(part_id!=PART_ID) return;
    view.onJointNameReceived(joint_id, name);
}

void TrunkScreenPresenter::onJointLimitsReceived(uint8_t part_id, int joint_id, float min_val, float max_val)
{
	if(part_id!=PART_ID) return;
    view.onJointLimitsReceived(joint_id, min_val, max_val);
}

void TrunkScreenPresenter::onModesReceived(uint8_t part_id, const uint8_t* modes, uint8_t count)
{
	if(part_id!=PART_ID) return;
    if (waitingForAck) return;

    for (uint8_t i=0; i<count && i<(uint8_t)modeJointTrunk.size(); i++)
    {
        modeJointTrunk[i] = static_cast<Mode>(modes[i]);
    }
    view.onModesReceived(modes, count);
}
void TrunkScreenPresenter::onEncodersReceived(uint8_t part_id, const float* encoders, uint8_t count)
{
	if(part_id!=PART_ID) return;
    view.onEncodersReceived(encoders, count);
}

void TrunkScreenPresenter::onCheckMotion(uint8_t part_id, uint8_t mask)
{
    if (part_id != PART_ID) return;
    if(selectedJoint < 0) return;

    bool jointDone = ((mask >> selectedJoint) & 0x01) != 0;

    if (jointDone)
    {
        blinking = false;
        finishedMove = true;
        tickCounter = 0;
        ticksGreen = TICKS_GREEN;

        view.setEncoderBoxColor(0x88EBA6);
    }
}
void TrunkScreenPresenter::onAckReceived(uint8_t error_code, uint8_t request_id)
{
    waitingForAck = false;
    ackTimeoutTicks = 0;

    if (error_code != 0)
    {
        blinking = false;
        finishedMove = false;
        tickCounter = 0;
        ticksGreen = 0;
        pendingMoveJointId = 0xFF;

        view.setEncoderBoxColor(0xFFFFFF);
        view.showAckError();
        return;
    }

    if(request_id == pendingMoveJointId)
    {
    	pendingMoveJointId = 0xFF;

    	blinking = true;
    	finishedMove = false;
    	tickCounter = 0;
    }
}
void TrunkScreenPresenter::onCommTimeout()
{
    blinking = false;
    finishedMove = false;
    tickCounter = 0;
    ticksGreen = 0;

    waitingForAck = false;
    ackTimeoutTicks = 0;
    pendingMoveJointId = 0xFF;

    view.setEncoderBoxColor(0xFFFFFF);
    view.onCommTimeout();
}

//-----------------PUSH MODES------------------------
void TrunkScreenPresenter::pushModesToView()
{
    std::vector<Mode*> Modes;
    for (Mode& m : modeJointTrunk)
    {
    	Modes.push_back(&m);
    }
    view.setJointModes(Modes);
}
