#ifndef RIGHTARMSCREENVIEW_HPP
#define RIGHTARMSCREENVIEW_HPP

#include <gui_generated/rightarmscreen_screen/RightArmScreenViewBase.hpp>
#include <gui/rightarmscreen_screen/RightArmScreenPresenter.hpp>
#include <gui/common/KeyboardListener.hpp>
#include <gui/common/Mode.hpp>
#include <touchgfx/Callback.hpp>
#include <stdint.h>
#include <vector>

class RightArmScreenView : public RightArmScreenViewBase, public KeyboardListener
{
public:
    RightArmScreenView();
    virtual ~RightArmScreenView() {}
    virtual void setupScreen() override;
    virtual void tearDownScreen() override;

    // KeyboardListener
    virtual void onKeyPressed(char c) override;
    virtual void onBackspace() override;
    virtual void onOk() override;
    virtual void onDecrease() override;
    virtual void onIncrease() override;

    //actualiza los colores
    void setJointModes (const std::vector<Mode*>& modes);
    void updateColorButton(int joint, Mode currentMode);

    //Responses del PC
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
    virtual void onJoint0RAPressed() override;
    virtual void onJoint1RAPressed() override;
    virtual void onJoint2RAPressed() override;
    virtual void onJoint3RAPressed() override;
    virtual void onJoint4RAPressed() override;
    virtual void onJoint5RAPressed() override;
    virtual void BotonStopRAPressed() override;
	virtual void BotonIdleRAPressed() override;
	virtual void BotonHomeRAPressed() override;
	virtual void BotonHomeRAJointPressed() override;
	virtual void BotonIdleRAJointPressed() override;

    void BotonOKAckPressed();

private:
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

    //Modal
    touchgfx::Callback<RightArmScreenView> cbModalPos;
    touchgfx::Callback<RightArmScreenView> cbModalIdle;
    void onModalPosPressed();
    void onModalIdlePressed();
    void applyModeToJoint(Mode newMode);
    void ModeOfJoint(Mode currentMode);

    // Mensaje de error del limite
    void showLimitError();
};

#endif // RIGHTARMSCREENVIEW_HPP
