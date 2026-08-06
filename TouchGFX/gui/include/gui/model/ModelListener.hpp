#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>
#include <stdint.h>

class ModelListener
{
public:
    ModelListener() : model(0) {}
    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    //--------------ON TICK--------------------
    virtual void onTick() {}

    //-----------------RESPONSES DEL PC-------------------
    virtual void onJointNameReceived(uint8_t part_id, int joint_id, const char* name) {}
    virtual void onJointLimitsReceived(uint8_t part_id, int joint_id, float min_val, float max_val) {}
    virtual void onModesReceived(uint8_t part_id, const uint8_t* modes, uint8_t count) {}
    virtual void onEncodersReceived(uint8_t part_id, const float* encoders, uint8_t count) {}
    virtual void onCheckMotion(uint8_t part_id, uint8_t motion_mask) {}
    virtual void onJointFaultReceived(uint8_t fault_code) {}
    virtual void onAckReceived(uint8_t error_code, uint8_t request_id) {}
    virtual void onCommTimeout() {}
    virtual void onLanguagesReceived(const char languages[][32], uint8_t count) {}
    virtual void onVoicesReceived(const char voices[][32], uint8_t count) {}
    virtual void onSynthesizeAckReceived() {}
    virtual void onSpeakingFinished() {}

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
