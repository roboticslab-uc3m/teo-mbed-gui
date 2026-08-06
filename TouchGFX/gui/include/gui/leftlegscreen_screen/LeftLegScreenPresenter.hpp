#ifndef LEFTLEGSCREENPRESENTER_HPP
#define LEFTLEGSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <gui/common/Mode.hpp>
#include <vector>
#include <stdint.h>

using namespace touchgfx;

class LeftLegScreenView;

class LeftLegScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    LeftLegScreenPresenter(LeftLegScreenView& v);
    virtual ~LeftLegScreenPresenter();
    virtual void activate();
    virtual void deactivate();

    //---------------- ON TICK -----------------
    virtual void onTick() override;

    // --------------- RESPONSES DEL PC ----------------------
    virtual void onJointNameReceived(uint8_t part_id, int joint_id, const char* name) override;
    virtual void onJointLimitsReceived(uint8_t part_id, int joint_id, float min_val, float max_val) override;
    virtual void onModesReceived(uint8_t part_id, const uint8_t* modes, uint8_t count) override;
    virtual void onEncodersReceived(uint8_t part_id, const float* encoders, uint8_t count) override;
    virtual void onCheckMotion(uint8_t part_id, uint8_t mask) override;
    virtual void onAckReceived(uint8_t error_code, uint8_t request_id) override;
    virtual void onCommTimeout() override;

    void notifyMoveJointSent(uint8_t reqId)
    {
        pendingMoveJointId = reqId;
        waitingForAck = true;
        ackTimeoutTicks = 0;
    }
    void notifyCommandSent(uint8_t reqId)
    {
        waitingForAck = true;
        ackTimeoutTicks = 0;
    }
    void notifyJointSelected(int joint)
    {
    	selectedJoint = joint;
    }

private:
    LeftLegScreenPresenter();

    LeftLegScreenView& view;
    std::vector<Mode> modeJointLeftLeg;

    void pushModesToView();

    // Parpadeo
    bool blinking = false;
    bool finishedMove = false;
    int tickCounter = 0;
    int ticksGreen = 0;
    static const int TICKS_BLINKING = 15;
    static const int TICKS_GREEN = 60;

    uint8_t pendingMoveJointId = 0xFF;
    int selectedJoint = -1;

    // Timeout de ACK
    bool waitingForAck = false;
    int ackTimeoutTicks = 0;

    static const int MAX_TICKS_ACK = 6;
};

#endif // LEFTLEGSCREENPRESENTER_HPP
