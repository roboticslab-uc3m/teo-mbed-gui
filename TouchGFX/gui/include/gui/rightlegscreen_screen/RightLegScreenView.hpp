#ifndef RIGHTLEGSCREENVIEW_HPP
#define RIGHTLEGSCREENVIEW_HPP

#include <gui_generated/rightlegscreen_screen/RightLegScreenViewBase.hpp>
#include <gui/rightlegscreen_screen/RightLegScreenPresenter.hpp>
#include <gui/common/KeyboardListener.hpp>
#include <gui/common/Mode.hpp>
#include <touchgfx/Callback.hpp>
#include <stdint.h>
#include <vector>

class RightLegScreenView : public RightLegScreenViewBase, public KeyboardListener
{
public:
    RightLegScreenView();
    virtual ~RightLegScreenView() {}
    virtual void setupScreen() override;
    virtual void tearDownScreen() override;

    // KeyboardListener
    virtual void onKeyPressed(char c) override;
    virtual void onBackspace() override;
    virtual void onOk() override;
    virtual void onDecrease() override;
    virtual void onIncrease() override;

    //Actualiza los colores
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

    //Virtual functions
    virtual void BotonModePressed() override;
    virtual void onJoint0RLPressed() override;
    virtual void onJoint1RLPressed() override;
    virtual void onJoint2RLPressed() override;
    virtual void onJoint3RLPressed() override;
    virtual void onJoint4RLPressed() override;
    virtual void onJoint5RLPressed() override;
    virtual void BotonStopRLPressed() override;
    virtual void BotonIdleRLPressed() override;
    virtual void BotonHomeRLPressed() override;
    virtual void BotonHomeRLJointPressed() override;
    virtual void BotonIdleRLJointPressed() override;

    void BotonOKAckPressed();

private:
    // Keyboard
    void addtoTextArea(char c);
    void backspaceTextArea();
    void setTextAreaToZero();
    void stepIntegerPart(int delta);
    float getCalculatorValue();

    //color
    touchgfx::colortype getColorCode(uint32_t hexRGB);

    //copia local del vector de modos
    std::vector<Mode*> currentJointModesVector;
    int JointSelected=-1;

    // Limites del PC
    float jointLimitMin[6] = {-200.0f, -200.0f, -200.0f, -200.0f, -200.0f, -200.0f};
    float jointLimitMax[6] = { 200.0f,  200.0f, 200.0f,  200.0f, 200.0f,  200.0f};
    bool  jointLimitsReceived[6] = {false, false, false, false, false, false};

    // modal
    touchgfx::Callback<RightLegScreenView> cbModalPos;
    touchgfx::Callback<RightLegScreenView> cbModalIdle;
    void onModalPosPressed();
    void onModalIdlePressed();
    void applyModeToJoint(Mode newMode);
    void ModeOfJoint(Mode currentMode);

    // Mensaje de error del limite
    void showLimitError();
};

#endif // RIGHTLEGSCREENVIEW_HPP
