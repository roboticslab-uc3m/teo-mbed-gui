#ifndef HEADSCREENVIEW_HPP
#define HEADSCREENVIEW_HPP

#include <gui_generated/headscreen_screen/HeadScreenViewBase.hpp>
#include <gui/headscreen_screen/HeadScreenPresenter.hpp>
#include <gui/common/KeyboardListener.hpp>
#include <gui/common/Mode.hpp>
#include <touchgfx/Callback.hpp>
#include <stdint.h>
#include <vector>

class HeadScreenView : public HeadScreenViewBase, public KeyboardListener
{
public:
    HeadScreenView();
    virtual ~HeadScreenView() {}
    virtual void setupScreen() override;
    virtual void tearDownScreen() override;

    // KeyboardListener
    virtual void onKeyPressed(char c) override;
    virtual void onBackspace() override;
    virtual void onOk() override;
    virtual void onDecrease() override;
    virtual void onIncrease() override;

    //Actualiza los colores
    void setJointModes(const std::vector<Mode*>& modes);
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

    // Virtual functions
    virtual void BotonModePressed() override;
    virtual void onJoint0HPressed() override;
    virtual void onJoint1HPressed() override;
    virtual void BotonStopHeadPressed() override;
    virtual void BotonIdleHeadPressed() override;
    virtual void BotonHomeHeadPressed() override;
    virtual void BotonHomeHeadJointPressed() override;
    virtual void BotonIdleHeadJointPressed() override;

    void BotonOKAckPressed();

private:
    // Keyboard
    void addtoTextArea(char c);
    void backspaceTextArea();
    void setTextAreaToZero();
    void stepIntegerPart(int delta);
    float getCalculatorValue();

    // Color
    touchgfx::colortype getColorCode(uint32_t hexRGB);

    // copia local del vector de modos
    std::vector<Mode*> currentJointModesVector;
    int JointSelected = -1;

    // Limites del PC
    float jointLimitMin[2] = {-200.0f, -200.0f};
    float jointLimitMax[2] = { 200.0f,  200.0f};
    bool  jointLimitsReceived[2] = {false, false};

    // Modal
    touchgfx::Callback<HeadScreenView> cbModalPos;
    touchgfx::Callback<HeadScreenView> cbModalIdle;
    void onModalPosPressed();
    void onModalIdlePressed();
    void applyModeToJoint(Mode newMode);
    void ModeOfJoint(Mode currentMode);

    // Mensaje de error del limite
    void showLimitError();
};

#endif // HEADSCREENVIEW_HPP
