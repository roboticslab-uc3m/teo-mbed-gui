#ifndef TRUNKSCREENVIEW_HPP
#define TRUNKSCREENVIEW_HPP

#include <gui_generated/trunkscreen_screen/TrunkScreenViewBase.hpp>
#include <gui/trunkscreen_screen/TrunkScreenPresenter.hpp>
#include <gui/common/KeyboardListener.hpp>
#include <gui/common/Mode.hpp>
#include <touchgfx/Callback.hpp>
#include <stdint.h>
#include <vector>

class TrunkScreenView : public TrunkScreenViewBase, public KeyboardListener
{
public:
    TrunkScreenView();
    virtual ~TrunkScreenView() {}
    virtual void setupScreen() override;
    virtual void tearDownScreen() override;

    //keyboardListener
    virtual void onKeyPressed(char c) override;
    virtual void onBackspace() override;
    virtual void onOk() override;
    virtual void onDecrease() override;
    virtual void onIncrease() override;

    //cambio de color de los botones de joints
    void setJointModes (const std::vector<Mode*>& modes);
    void updateColorButton(int joint, Mode currentMode);

    //Responses del pc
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
    virtual void onJoint0TPressed() override;
    virtual void onJoint1TPressed() override;
    virtual void BotonStopTrunkPressed() override;
	virtual void BotonIdleTrunkPressed() override;
	virtual void BotonHomeTrunkPressed() override;
	virtual void BotonIdleTrunkjointPressed() override;
	virtual void BotonHomeTrunkJointPressed() override;

    void BotonOKAckPressed();

private:
	// keyboard
    void addtoTextArea(char c);
    void backspaceTextArea();
    void setTextAreaToZero();
    void stepIntegerPart(int delta);
    float getCalculatorValue();

    // color
    touchgfx::colortype getColorCode(uint32_t hexRGB);

    //Estado interno
    std::vector<Mode*> currentJointModesVector;
    int JointSelected=-1;

    // Limites del PC
    float jointLimitMin[2]= {-200.0f, -200.0f};
    float jointLimitMax[2] = { 200.0f,  200.0f};
    bool  jointLimitsReceived[2] = {false, false};

    //modal
    touchgfx::Callback<TrunkScreenView> cbModalPos;
    touchgfx::Callback<TrunkScreenView> cbModalIdle;
    void onModalPosPressed();
    void onModalIdlePressed();
    void applyModeToJoint(Mode newMode);
    void ModeOfJoint(Mode currentMode);

    //mensaje de error del limite
    void showLimitError();
};

#endif // TRUNKSCREENVIEW_HPP
