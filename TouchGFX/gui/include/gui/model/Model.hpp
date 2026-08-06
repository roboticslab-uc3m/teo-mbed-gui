#ifndef MODEL_HPP
#define MODEL_HPP

#include <stdint.h>

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();

    //--------------VENTILDORES---------------------
    void requestFan1(bool on);
    void requestFan2(bool on);
    void requestFan3(bool on);

    //--------------MOTORES BOTONERA-----------------------
    void requestHeadNeck(bool on);
    void requestHeadCPU(bool on);
    void requestLeftArm(bool on);
    void requestArmsCPU(bool on);
    void requestRightArm(bool on);
    void requestLeftLeg(bool on);
    void requestLegsCPU(bool on);
    void requestRightLeg(bool on);

protected:
    ModelListener* modelListener;

private:
    static const uint32_t COMM_TIMEOUT_MS = 5000;
    bool commTimeoutFired = false;
};

#endif // MODEL_HPP
