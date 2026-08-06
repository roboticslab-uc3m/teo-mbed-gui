#include <gui/leftarmscreen_screen/LeftArmScreenView.hpp>
#include <gui/leftarmscreen_screen/LeftArmScreenPresenter.hpp>
#include <vector>

static const uint8_t PART_ID = 2;
static const uint8_t LA_JOINT_COUNT = 6;

LeftArmScreenPresenter::LeftArmScreenPresenter(LeftArmScreenView& v)
    : view(v)
{
    for (uint8_t i=0; i<LA_JOINT_COUNT; i++)
    {
    	modeJointLeftArm.push_back(Mode::STANDBY);
    }
}
LeftArmScreenPresenter::~LeftArmScreenPresenter()
{
}

void LeftArmScreenPresenter::activate()
{
    pushModesToView();
}

void LeftArmScreenPresenter::deactivate()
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

//------------------- ON TICK -------------------------
void LeftArmScreenPresenter::onTick()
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

//----------------- RESPONSES DEL PC--------------------
void LeftArmScreenPresenter::onJointNameReceived(uint8_t part_id, int joint_id, const char* name)
{
	if(part_id!=PART_ID) return;
    view.onJointNameReceived(joint_id, name);
}
void LeftArmScreenPresenter::onJointLimitsReceived(uint8_t part_id, int joint_id, float min_val, float max_val)
{
	if(part_id!=PART_ID) return;
    view.onJointLimitsReceived(joint_id, min_val, max_val);
}
void LeftArmScreenPresenter::onModesReceived(uint8_t part_id, const uint8_t* modes, uint8_t count)
{
    if (part_id != PART_ID) return;
    if (waitingForAck) return;

    for (uint8_t i=0; i<count && i<(uint8_t)modeJointLeftArm.size(); i++)
    {
    	modeJointLeftArm[i] = static_cast<Mode>(modes[i]);
    }
    view.onModesReceived(modes, count);
}
void LeftArmScreenPresenter::onEncodersReceived(uint8_t part_id, const float* encoders, uint8_t count)
{
    if (part_id != PART_ID) return;
    view.onEncodersReceived(encoders, count);
}

void LeftArmScreenPresenter::onCheckMotion(uint8_t part_id, uint8_t mask)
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
void LeftArmScreenPresenter::onAckReceived(uint8_t error_code, uint8_t request_id)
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
void LeftArmScreenPresenter::onCommTimeout()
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

//----------------- PUSH MODES TO VIEW-------------------------------
void LeftArmScreenPresenter::pushModesToView()
{
    std::vector<Mode*> Modes;
    for (Mode& m : modeJointLeftArm)
    {
    	Modes.push_back(&m);
    }
    view.setJointModes(Modes);
}
