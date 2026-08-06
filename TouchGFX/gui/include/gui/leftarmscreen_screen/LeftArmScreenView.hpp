#ifndef LEFTARMSCREENVIEW_HPP
#define LEFTARMSCREENVIEW_HPP

#include <gui_generated/leftarmscreen_screen/LeftArmScreenViewBase.hpp>
#include <gui/leftarmscreen_screen/LeftArmScreenPresenter.hpp>
#include <gui/common/KeyboardListener.hpp>
#include <gui/common/Mode.hpp>
#include <touchgfx/Callback.hpp>
#include <stdint.h>
#include <vector>

class LeftArmScreenView : public LeftArmScreenViewBase, public KeyboardListener
{
public:
    LeftArmScreenView();
    virtual ~LeftArmScreenView() {}
    virtual void setupScreen() override;
    virtual void tearDownScreen() override;

    //keyboardListener
    virtual void onKeyPressed (char c) override;
    virtual void onBackspace() override;
    virtual void onOk() override;
    virtual void onDecrease() override;
    virtual void onIncrease() override;

    // Actualiza los colores
    void setJointModes (const std::vector<Mode*>& modes);
    void updateColorButton(int joint, Mode currentMode);

    // Responses del PC
    void onJointNameReceived(int joint_id, const char* name);
    void onJointLimitsReceived(int joint_id, float min_val, float max_val);
    void onModesReceived(const uint8_t* modes, uint8_t count);
    void onEncodersReceived(const float* encoders, uint8_t count);
    void onCommTimeout();
    void setEncoderBoxColor(uint32_t hexRGB);

    // Mensajes de error
    void showAckError();
    void showTimeout();

    //virtual functions
    virtual void BotonModePressed() override;
    virtual void onJoint0LAPressed() override;
    virtual void onJoint1LAPressed() override;
    virtual void onJoint2LAPressed() override;
    virtual void onJoint3LAPressed() override;
    virtual void onJoint4LAPressed() override;
    virtual void onJoint5LAPressed() override;
    virtual void BotonStopLAPressed() override;
    virtual void BotonIdleLAPressed() override;
    virtual void BotonHomeLAPressed() override;
    virtual void BotonHomeLAJointPressed() override;
    virtual void BotonIdleLAJointPressed() override;

    void BotonOKAckPressed();

private:
    // keyboard
    void addtoTextArea(char c);
    void backspaceTextArea();
    void setTextAreaToZero();
    void stepIntegerPart(int delta);
    float getCalculatorValue();

    //color
    touchgfx::colortype getColorCode(uint32_t hexRGB);

    //Estado interno de los modos
    std::vector<Mode*> currentJointModesVector;
    int JointSelected=-1;

    //Limites del PC
    float jointLimitMin[6] = {-200.0f, -200.0f, -200.0f, -200.0f, -200.0f, -200.0f};
    float jointLimitMax[6] = { 200.0f,  200.0f, 200.0f,  200.0f, 200.0f,  200.0f};
    bool  jointLimitsReceived[6] = {false, false,false, false, false, false};

    //modal
    touchgfx::Callback<LeftArmScreenView> cbModalPos;
    touchgfx::Callback<LeftArmScreenView> cbModalIdle;
    void onModalPosPressed();
    void onModalIdlePressed();
    void applyModeToJoint(Mode newMode);
    void ModeOfJoint(Mode currentMode);

    // Mensaje de error del limite
    void showLimitError();
};

#endif // LEFTARMSCREENVIEW_HPP
