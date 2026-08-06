#include <gui/rightlegscreen_screen/RightLegScreenView.hpp>
#include <gui/rightlegscreen_screen/RightLegScreenPresenter.hpp>
#include <touchgfx/Unicode.hpp>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <touchgfx/Color.hpp>

extern "C" {
    #include "SerialProtocol.h"
    #include "stm32f7xx_hal.h"
    extern UART_HandleTypeDef huart1;
}
static const uint8_t PART_ID_RL = 5;
static const int RL_JOINT_COUNT = 6;
static const int MAX_INPUT_CHARS = 8;

//---------------MEMORIA CACHE PARA LIMITES Y NOMBRES--------------
static bool nameLoaded[6] = {false, false, false, false, false, false};
static char nameCache[6][32] = {{0}, {0}, {0}, {0}, {0}, {0}};
static bool limitsLoaded[6] = {false, false, false, false, false, false};
static float limitMinCache[6] = {-200.0f, -200.0f, -200.0f, -200.0f, -200.0f, -200.0f};
static float limitMaxCache[6] = { 200.0f,  200.0f,  200.0f,  200.0f,  200.0f,  200.0f};

//---------------------------REQUEST------------------------------
static bool sendRequest(uint8_t opCode, uint8_t part_id, uint8_t joint_id, float target, const uint8_t* extra, uint8_t extra_len, uint8_t* sentReqId)
{
	uint8_t reqId= request_id++;
    uint8_t Message[FRAME_MAX_SIZE];
    uint16_t length = encodeRequest(Message, opCode, part_id, joint_id, target, reqId, extra, extra_len);

    if (length > 0)
    {
    	HAL_UART_Transmit(&huart1, Message, length, 100);
    }

    if(sentReqId != nullptr)
    {
    	*sentReqId = reqId;
    }
    return true;
}

//---------------------- SETUP SCREEN---------------------------
RightLegScreenView::RightLegScreenView()
	: cbModalPos(this, &RightLegScreenView::onModalPosPressed),
	  cbModalIdle(this, &RightLegScreenView::onModalIdlePressed)
{
}

void RightLegScreenView::setupScreen()
{
    RightLegScreenViewBase::setupScreen();
    numericKeyboardRightLeg.setListener(this);

    modeWindowRightLeg.setPosCallback(cbModalPos);
    modeWindowRightLeg.setIdleCallback(cbModalIdle);
    modeWindowRightLeg.close();

    mensajeACK.setVisible(false);
    mensajeACK.invalidate();
    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();
    mensajeLimitesRL.setVisible(false);
    mensajeLimitesRL.invalidate();

    BotonHomeRLJoint.setTouchable(false);
    BotonHomeRLJoint.setAlpha(100);
    BotonHomeRLJoint.invalidate();
    BotonIdleRLJoint.setTouchable(false);
    BotonIdleRLJoint.setAlpha(100);
    BotonIdleRLJoint.invalidate();
    Boton_mode_Right_Leg.setTouchable(false);
    Boton_mode_Right_Leg.setAlpha(100);
    Boton_mode_Right_Leg.invalidate();

    for(int i=0; i<6; i++)
    {
    	if(!nameLoaded[i])
    	{
        	sendRequest(GET_JOINT_NAME,   PART_ID_RL, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointNameReceived(i, nameCache[i]);
    	}
    	if(!limitsLoaded[i])
    	{
        	sendRequest(GET_JOINT_LIMITS, PART_ID_RL, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointLimitsReceived(i, limitMinCache[i], limitMaxCache[i]);
    	}
    }
}

void RightLegScreenView::tearDownScreen()
{
    RightLegScreenViewBase::tearDownScreen();
}

//---------------- RIGHT LEG CONTROL---------------------
void RightLegScreenView::BotonStopRLPressed()
{
    uint8_t reqId;
    if(sendRequest(STOP_PART, PART_ID_RL, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightLegScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void RightLegScreenView::BotonIdleRLPressed()
{
    uint8_t reqId;
    if(sendRequest(IDLE_PART, PART_ID_RL, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightLegScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void RightLegScreenView::BotonHomeRLPressed()
{
    uint8_t reqId;
    if(sendRequest(HOME_PART, PART_ID_RL, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightLegScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}

//----------------- JOINT CONTROL ------------------------
void RightLegScreenView::BotonHomeRLJointPressed()
{
    if (JointSelected < 0) return;
    uint8_t reqId;
    if(sendRequest(HOME_JOINT, PART_ID_RL, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightLegScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void RightLegScreenView::BotonIdleRLJointPressed()
{
    if (JointSelected < 0) return;
    uint8_t reqId;

    if(sendRequest(IDLE_JOINT, PART_ID_RL, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightLegScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }

    if (JointSelected < (int)currentJointModesVector.size() && currentJointModesVector[JointSelected] != nullptr)
    {
        *currentJointModesVector[JointSelected] = Mode::IDLE;
        updateColorButton(JointSelected, Mode::IDLE);
        ModeOfJoint(Mode::IDLE);
    }
}

//------------------ BOTON RUN----------------------------
void RightLegScreenView::onOk()
{
    if (JointSelected < 0) return;

    if (mensajeLimitesRL.isVisible())
    {
        mensajeLimitesRL.setVisible(false);
        mensajeLimitesRL.invalidate();
    }

    float target = getCalculatorValue();

    if (jointLimitsReceived[JointSelected])
    {
        if (target < jointLimitMin[JointSelected] || target > jointLimitMax[JointSelected])
        {
            showLimitError();
            return;
        }
    }

    uint8_t reqId;

    if(sendRequest(MOVE_JOINT, PART_ID_RL, (uint8_t)JointSelected, target, nullptr, 0, &reqId))
    {
        static_cast<RightLegScreenPresenter*>(presenter)->notifyMoveJointSent(reqId);
    }
}

//-------------------- BOTON MODE-----------------------------
void RightLegScreenView::BotonModePressed()
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected) return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

	Mode currentMode=*currentJointModesVector[JointSelected];

	if(currentMode==Mode::POS) return;

	if (currentMode==Mode::HARDWAREFAULT)
	{
		modeWindowRightLeg.openToIdle();
	}
	else
	{
		modeWindowRightLeg.openToPos();
	}
}

//----------------- SELECCION DEL JOINT ---------------------
void RightLegScreenView::onJoint0RLPressed()
{
	JointSelected= 0;

    static_cast<RightLegScreenPresenter*>(presenter)->notifyJointSelected(0);

	BotonJoint0RL.setPressed(true);
	BotonJoint1RL.setPressed(false);
	BotonJoint2RL.setPressed(false);
	BotonJoint3RL.setPressed(false);
	BotonJoint4RL.setPressed(false);
	BotonJoint5RL.setPressed(false);
    BotonJoint0RL.invalidate();
    BotonJoint1RL.invalidate();
    BotonJoint2RL.invalidate();
	BotonJoint3RL.invalidate();
	BotonJoint4RL.invalidate();
	BotonJoint5RL.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint2.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint3.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint4.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint5.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint0.invalidate();
	NameJoint1.invalidate();
	NameJoint2.invalidate();
	NameJoint3.invalidate();
	NameJoint4.invalidate();
	NameJoint5.invalidate();

    BotonHomeRLJoint.setTouchable(true);
    BotonHomeRLJoint.setAlpha(255);
    BotonHomeRLJoint.invalidate();
    BotonIdleRLJoint.setTouchable(true);
    BotonIdleRLJoint.setAlpha(255);
    BotonIdleRLJoint.invalidate();
    Boton_mode_Right_Leg.setTouchable(true);
    Boton_mode_Right_Leg.setAlpha(255);
    Boton_mode_Right_Leg.invalidate();

    if (currentJointModesVector.size() > 0 && currentJointModesVector[0])
    {
    	ModeOfJoint(*currentJointModesVector[0]);
    }
}
void RightLegScreenView::onJoint1RLPressed()
{
	JointSelected= 1;

    static_cast<RightLegScreenPresenter*>(presenter)->notifyJointSelected(1);

	BotonJoint0RL.setPressed(false);
	BotonJoint1RL.setPressed(true);
	BotonJoint2RL.setPressed(false);
	BotonJoint3RL.setPressed(false);
	BotonJoint4RL.setPressed(false);
	BotonJoint5RL.setPressed(false);
    BotonJoint0RL.invalidate();
    BotonJoint1RL.invalidate();
    BotonJoint2RL.invalidate();
	BotonJoint3RL.invalidate();
	BotonJoint4RL.invalidate();
	BotonJoint5RL.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint2.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint3.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint4.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint5.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint0.invalidate();
	NameJoint1.invalidate();
	NameJoint2.invalidate();
	NameJoint3.invalidate();
	NameJoint4.invalidate();
	NameJoint5.invalidate();

    BotonHomeRLJoint.setTouchable(true);
    BotonHomeRLJoint.setAlpha(255);
    BotonHomeRLJoint.invalidate();
    BotonIdleRLJoint.setTouchable(true);
    BotonIdleRLJoint.setAlpha(255);
    BotonIdleRLJoint.invalidate();
    Boton_mode_Right_Leg.setTouchable(true);
    Boton_mode_Right_Leg.setAlpha(255);
    Boton_mode_Right_Leg.invalidate();

    if (currentJointModesVector.size() > 1 && currentJointModesVector[1])
    {
    	ModeOfJoint(*currentJointModesVector[1]);
    }
}
void RightLegScreenView::onJoint2RLPressed()
{
	JointSelected= 2;

    static_cast<RightLegScreenPresenter*>(presenter)->notifyJointSelected(2);

	BotonJoint0RL.setPressed(false);
	BotonJoint1RL.setPressed(false);
	BotonJoint2RL.setPressed(true);
	BotonJoint3RL.setPressed(false);
	BotonJoint4RL.setPressed(false);
	BotonJoint5RL.setPressed(false);
    BotonJoint0RL.invalidate();
    BotonJoint1RL.invalidate();
    BotonJoint2RL.invalidate();
	BotonJoint3RL.invalidate();
	BotonJoint4RL.invalidate();
	BotonJoint5RL.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint2.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint3.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint4.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint5.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint0.invalidate();
	NameJoint1.invalidate();
	NameJoint2.invalidate();
	NameJoint3.invalidate();
	NameJoint4.invalidate();
	NameJoint5.invalidate();

    BotonHomeRLJoint.setTouchable(true);
    BotonHomeRLJoint.setAlpha(255);
    BotonHomeRLJoint.invalidate();
    BotonIdleRLJoint.setTouchable(true);
    BotonIdleRLJoint.setAlpha(255);
    BotonIdleRLJoint.invalidate();
    Boton_mode_Right_Leg.setTouchable(true);
    Boton_mode_Right_Leg.setAlpha(255);
    Boton_mode_Right_Leg.invalidate();

    if (currentJointModesVector.size() > 2 && currentJointModesVector[2])
    {
    	ModeOfJoint(*currentJointModesVector[2]);
    }
}
void RightLegScreenView::onJoint3RLPressed()
{
	JointSelected= 3;

    static_cast<RightLegScreenPresenter*>(presenter)->notifyJointSelected(3);

	BotonJoint0RL.setPressed(false);
	BotonJoint1RL.setPressed(false);
	BotonJoint2RL.setPressed(false);
	BotonJoint3RL.setPressed(true);
	BotonJoint4RL.setPressed(false);
	BotonJoint5RL.setPressed(false);
    BotonJoint0RL.invalidate();
    BotonJoint1RL.invalidate();
    BotonJoint2RL.invalidate();
	BotonJoint3RL.invalidate();
	BotonJoint4RL.invalidate();
	BotonJoint5RL.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint2.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint3.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint4.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint5.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint0.invalidate();
	NameJoint1.invalidate();
	NameJoint2.invalidate();
	NameJoint3.invalidate();
	NameJoint4.invalidate();
	NameJoint5.invalidate();

    BotonHomeRLJoint.setTouchable(true);
    BotonHomeRLJoint.setAlpha(255);
    BotonHomeRLJoint.invalidate();
    BotonIdleRLJoint.setTouchable(true);
    BotonIdleRLJoint.setAlpha(255);
    BotonIdleRLJoint.invalidate();
    Boton_mode_Right_Leg.setTouchable(true);
    Boton_mode_Right_Leg.setAlpha(255);
    Boton_mode_Right_Leg.invalidate();

    if (currentJointModesVector.size() > 3 && currentJointModesVector[3])
    {
    	ModeOfJoint(*currentJointModesVector[3]);
    }
}
void RightLegScreenView::onJoint4RLPressed()
{
	JointSelected= 4;

    static_cast<RightLegScreenPresenter*>(presenter)->notifyJointSelected(4);

	BotonJoint0RL.setPressed(false);
	BotonJoint1RL.setPressed(false);
	BotonJoint2RL.setPressed(false);
	BotonJoint3RL.setPressed(false);
	BotonJoint4RL.setPressed(true);
	BotonJoint5RL.setPressed(false);
    BotonJoint0RL.invalidate();
    BotonJoint1RL.invalidate();
    BotonJoint2RL.invalidate();
	BotonJoint3RL.invalidate();
	BotonJoint4RL.invalidate();
	BotonJoint5RL.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint2.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint3.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint4.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint5.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint0.invalidate();
	NameJoint1.invalidate();
	NameJoint2.invalidate();
	NameJoint3.invalidate();
	NameJoint4.invalidate();
	NameJoint5.invalidate();

    BotonHomeRLJoint.setTouchable(true);
    BotonHomeRLJoint.setAlpha(255);
    BotonHomeRLJoint.invalidate();
    BotonIdleRLJoint.setTouchable(true);
    BotonIdleRLJoint.setAlpha(255);
    BotonIdleRLJoint.invalidate();
    Boton_mode_Right_Leg.setTouchable(true);
    Boton_mode_Right_Leg.setAlpha(255);
    Boton_mode_Right_Leg.invalidate();

    if (currentJointModesVector.size() > 4 && currentJointModesVector[4])
    {
    	ModeOfJoint(*currentJointModesVector[4]);
    }
}
void RightLegScreenView::onJoint5RLPressed()
{
	JointSelected= 5;

	static_cast<RightLegScreenPresenter*>(presenter)->notifyJointSelected(5);

	BotonJoint0RL.setPressed(false);
	BotonJoint1RL.setPressed(false);
	BotonJoint2RL.setPressed(false);
	BotonJoint3RL.setPressed(false);
	BotonJoint4RL.setPressed(false);
	BotonJoint5RL.setPressed(true);
    BotonJoint0RL.invalidate();
    BotonJoint1RL.invalidate();
    BotonJoint2RL.invalidate();
	BotonJoint3RL.invalidate();
	BotonJoint4RL.invalidate();
	BotonJoint5RL.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint2.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint3.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint4.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint5.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint0.invalidate();
	NameJoint1.invalidate();
	NameJoint2.invalidate();
	NameJoint3.invalidate();
	NameJoint4.invalidate();
	NameJoint5.invalidate();

    BotonHomeRLJoint.setTouchable(true);
    BotonHomeRLJoint.setAlpha(255);
    BotonHomeRLJoint.invalidate();
    BotonIdleRLJoint.setTouchable(true);
    BotonIdleRLJoint.setAlpha(255);
    BotonIdleRLJoint.invalidate();
    Boton_mode_Right_Leg.setTouchable(true);
    Boton_mode_Right_Leg.setAlpha(255);
    Boton_mode_Right_Leg.invalidate();

    if (currentJointModesVector.size() > 5 && currentJointModesVector[5])
    {
    	ModeOfJoint(*currentJointModesVector[5]);
    }
}

//------------------ CALLBACK DEL MODAL-----------------
void RightLegScreenView::onModalPosPressed()
{
    applyModeToJoint(Mode::POS);

    if (JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::POS);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_RL, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<RightLegScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}
void RightLegScreenView::onModalIdlePressed()
{
    applyModeToJoint(Mode::IDLE);

    if (JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::IDLE);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_RL, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<RightLegScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}

void RightLegScreenView::applyModeToJoint(Mode newMode)
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected) return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

    *currentJointModesVector[JointSelected] = newMode;
    updateColorButton(JointSelected, newMode);
    ModeOfJoint(newMode);
}
void RightLegScreenView::ModeOfJoint(Mode currentMode)
{
	if(currentMode==Mode::POS)
	{
		numericKeyboardRightLeg.setVisible(true);
		numericKeyboardRightLeg.invalidate();
		Boton_mode_Right_Leg.setTouchable(false);
		Boton_mode_Right_Leg.setAlpha(128);
		Boton_mode_Right_Leg.invalidate();
	}
	else
	{
		numericKeyboardRightLeg.setVisible(false);
		numericKeyboardRightLeg.invalidate();
		Boton_mode_Right_Leg.setTouchable(true);
		Boton_mode_Right_Leg.setAlpha(255);
		Boton_mode_Right_Leg.invalidate();
	}
}

//-------------------- RESPONSES DEL PC -----------------------
void RightLegScreenView::onJointNameReceived(int joint_id, const char* name)
{
    if (joint_id<0 || joint_id>=RL_JOINT_COUNT) return;

    strncpy(nameCache[joint_id], name, 31);
    nameCache[joint_id][31] = '\0';
    nameLoaded[joint_id] = true;

    switch(joint_id)
    {
    case 0:
        touchgfx::Unicode::fromUTF8((uint8_t*)name, NameJoint0Buffer, NAMEJOINT0_SIZE);
        NameJoint0.invalidate();
        break;
    case 1:
        touchgfx::Unicode::fromUTF8((uint8_t*)name, NameJoint1Buffer, NAMEJOINT1_SIZE);
        NameJoint1.invalidate();
        break;
    case 2:
        touchgfx::Unicode::fromUTF8((uint8_t*)name, NameJoint2Buffer, NAMEJOINT2_SIZE);
        NameJoint2.invalidate();
        break;
    case 3:
        touchgfx::Unicode::fromUTF8((uint8_t*)name, NameJoint3Buffer, NAMEJOINT3_SIZE);
        NameJoint3.invalidate();
        break;
    case 4:
        touchgfx::Unicode::fromUTF8((uint8_t*)name, NameJoint4Buffer, NAMEJOINT4_SIZE);
        NameJoint4.invalidate();
        break;
    case 5:
        touchgfx::Unicode::fromUTF8((uint8_t*)name, NameJoint5Buffer, NAMEJOINT5_SIZE);
        NameJoint5.invalidate();
        break;
    default:
    	break;
    }
}
void RightLegScreenView::onJointLimitsReceived(int joint_id, float min_val, float max_val)
{
    if (joint_id<0 || joint_id>=RL_JOINT_COUNT) return;

    limitMinCache[joint_id] = min_val;
    limitMaxCache[joint_id] = max_val;
    limitsLoaded[joint_id]  = true;

    jointLimitMin[joint_id] = min_val;
    jointLimitMax[joint_id] = max_val;
    jointLimitsReceived[joint_id] = true;
}
void RightLegScreenView::onModesReceived(const uint8_t* modes, uint8_t count)
{
    for (uint8_t i=0; i<count && i<RL_JOINT_COUNT; i++)
    {
        if (i<currentJointModesVector.size() && currentJointModesVector[i]!=nullptr)
        {
            *currentJointModesVector[i] = static_cast<Mode>(modes[i]);
            updateColorButton(i, *currentJointModesVector[i]);
        }
    }
    if (JointSelected>=0 && JointSelected < (int)currentJointModesVector.size() && currentJointModesVector[JointSelected] != nullptr)
    {
        ModeOfJoint(*currentJointModesVector[JointSelected]);
    }
}
void RightLegScreenView::onEncodersReceived(const float* encoders, uint8_t count)
{
    if (JointSelected<0 || JointSelected>=(int)count) return;

    char texto[16];

    snprintf(texto, sizeof(texto), "%.2f", encoders[JointSelected]);
    touchgfx::Unicode::fromUTF8((uint8_t*)texto, TextAreaEncoderRLBuffer, TEXTAREAENCODERRL_SIZE);
    TextAreaEncoderRL.invalidate();
}

//--------------------- COLORES Y MENSAJES DE ERROR --------------------
void RightLegScreenView::onCommTimeout()
{
    for (int i=0; i<RL_JOINT_COUNT; i++)
    {
        nameLoaded[i]   = false;
        limitsLoaded[i] = false;
        jointLimitsReceived[i] = false;
    }
    showTimeout();
}
void RightLegScreenView::setEncoderBoxColor(uint32_t hexRGB)
{
    BoxEncoderRL.setColor(getColorCode(hexRGB));
    BoxEncoderRL.invalidate();
}

void RightLegScreenView::showLimitError()
{
	mensajeLimitesRL.setVisible(true);
	mensajeLimitesRL.invalidate();
}
void RightLegScreenView::showAckError()
{
    mensajeACK.setVisible(true);
    mensajeACK.invalidate();
}
void RightLegScreenView::showTimeout()
{
	numericKeyboardRightLeg.setVisible(false);
    numericKeyboardRightLeg.invalidate();
    mensajeTimeout.setVisible(true);
    mensajeTimeout.invalidate();
}

void RightLegScreenView::BotonOKAckPressed()
{
    mensajeACK.setVisible(false);
    mensajeACK.invalidate();

    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();

    mensajeLimitesRL.setVisible(false);
    mensajeLimitesRL.invalidate();
}

//--------------------- MODOS DE LOS JOINTS ------------------
void RightLegScreenView::setJointModes (const std::vector<Mode*>& modes)
{
	currentJointModesVector = modes;
	for(int i=0; i<RL_JOINT_COUNT && i<(int)modes.size(); i++)
	{
		if(modes[i]!=nullptr)
		{
			updateColorButton(i, *modes[i]);
		}
	}
}
void RightLegScreenView::updateColorButton(int joint, Mode currentMode)
{
    touchgfx::colortype color;

	switch(currentMode)
	{
	case Mode::IDLE:
		color=getColorCode(0xFAE77A);
		break;
	case Mode::POS:
		color=getColorCode(0x88EBA6);
		break;
	case Mode::POSDIR:
		color=getColorCode(0x22BD50);
		break;
	case Mode::MIX:
		color=getColorCode(0x9AEDE2);
		break;
	case Mode::VEL:
		color=getColorCode(0x7FB8E3);
		break;
	case Mode::TOR:
		color=getColorCode(0xE37F81);
		break;
	case Mode::PWM:
		color=getColorCode(0xF5D3D3);
		break;
	case Mode::CURRENT:
		color=getColorCode(0xFAA652);
		break;
	case Mode::HARDWAREFAULT:
		color=getColorCode(0xFA4848);
		break;
	case Mode::STANDBY:
		color=getColorCode(0xBFBFBF);
		break;
	default:
		color=getColorCode(0xFFFFFF);
		break;
	}

	switch(joint)
	{
	case 0:
		BotonJoint0RL.setBoxWithBorderColors(color,color,color,color);
		BotonJoint0RL.invalidate();
		break;
	case 1:
		BotonJoint1RL.setBoxWithBorderColors(color,color,color,color);
		BotonJoint1RL.invalidate();
		break;
	case 2:
		BotonJoint2RL.setBoxWithBorderColors(color,color,color,color);
		BotonJoint2RL.invalidate();
		break;
	case 3:
		BotonJoint3RL.setBoxWithBorderColors(color,color,color,color);
		BotonJoint3RL.invalidate();
		break;
	case 4:
		BotonJoint4RL.setBoxWithBorderColors(color,color,color,color);
		BotonJoint4RL.invalidate();
		break;
	case 5:
		BotonJoint5RL.setBoxWithBorderColors(color,color,color,color);
		BotonJoint5RL.invalidate();
		break;
	default:
		break;
	}
}

// ------------------ NUMERIC KEYBOARD ---------------------
void RightLegScreenView::onKeyPressed(char c)
{
	if(mensajeLimitesRL.isVisible())
	{
		mensajeLimitesRL.setVisible(false);
		mensajeLimitesRL.invalidate();
	}
    if ((c >= '0' && c <= '9') || c == '.' || c == '-')
    {
        addtoTextArea(c);
    }
}
void RightLegScreenView::onBackspace()
{
    backspaceTextArea();
}
void RightLegScreenView::onIncrease()
{
    stepIntegerPart(+1);
    TextAreaRightLeg_calculator.invalidate();
}
void RightLegScreenView::onDecrease()
{
    stepIntegerPart(-1);
    TextAreaRightLeg_calculator.invalidate();
}
float RightLegScreenView::getCalculatorValue()
{
    char target[16];
    touchgfx::Unicode::toUTF8(TextAreaRightLeg_calculatorBuffer, (uint8_t*)target, sizeof(target));

    target[sizeof(target) - 1] = '\0';
    return (float)atof(target);
}
void RightLegScreenView::addtoTextArea(char c)
{
    int len = touchgfx::Unicode::strlen(TextAreaRightLeg_calculatorBuffer);

    if (len == 1 && TextAreaRightLeg_calculatorBuffer[0] == '0' && (c >= '0' && c <= '9'))
    {
        TextAreaRightLeg_calculatorBuffer[0] = (touchgfx::Unicode::UnicodeChar)c;
        TextAreaRightLeg_calculatorBuffer[1] = 0;
        TextAreaRightLeg_calculator.invalidate();
        return;
    }

    if (c == '.')
    {
        for (int i = 0; i < len; i++)
        {
            if (TextAreaRightLeg_calculatorBuffer[i] == '.')
            {
                return;
            }
        }
    }

    if (c == '-')
    {
        if (len == 1 && TextAreaRightLeg_calculatorBuffer[0] == '0')
        {
            TextAreaRightLeg_calculatorBuffer[0] = '-';
            TextAreaRightLeg_calculatorBuffer[1] = 0;
            TextAreaRightLeg_calculator.invalidate();
            return;
        }

        if (len == 1 && TextAreaRightLeg_calculatorBuffer[0] == '-')
        {
            setTextAreaToZero();
            return;
        }

        if (TextAreaRightLeg_calculatorBuffer[0] == '-')
        {
            for (int i = 0; i < len; i++)
            {
                TextAreaRightLeg_calculatorBuffer[i] = TextAreaRightLeg_calculatorBuffer[i + 1];
            }
            TextAreaRightLeg_calculator.invalidate();
            return;
        }

        if (len < (TEXTAREARIGHTLEG_CALCULATOR_SIZE - 1) && (len + 1) <= MAX_INPUT_CHARS)
        {
            for (int i = len; i >= 0; i--)
            {
                TextAreaRightLeg_calculatorBuffer[i + 1] = TextAreaRightLeg_calculatorBuffer[i];
            }
            TextAreaRightLeg_calculatorBuffer[0] = '-';
            TextAreaRightLeg_calculator.invalidate();
        }
        return;
    }
    if (len < (TEXTAREARIGHTLEG_CALCULATOR_SIZE - 1) && len < MAX_INPUT_CHARS)
    {
        TextAreaRightLeg_calculatorBuffer[len] = (touchgfx::Unicode::UnicodeChar)c;
        TextAreaRightLeg_calculatorBuffer[len + 1] = 0;
        TextAreaRightLeg_calculator.invalidate();
    }
}
void RightLegScreenView::backspaceTextArea()
{
    int len = touchgfx::Unicode::strlen(TextAreaRightLeg_calculatorBuffer);

    if (len <= 1)
    {
        setTextAreaToZero();
        return;
    }

    TextAreaRightLeg_calculatorBuffer[len - 1] = 0;

    if (TextAreaRightLeg_calculatorBuffer[0] == '-' && TextAreaRightLeg_calculatorBuffer[1] == 0)
    {
        setTextAreaToZero();
        return;
    }

    TextAreaRightLeg_calculator.invalidate();
}
void RightLegScreenView::setTextAreaToZero()
{
    TextAreaRightLeg_calculatorBuffer[0] = '0';
    TextAreaRightLeg_calculatorBuffer[1] = 0;
    TextAreaRightLeg_calculator.invalidate();
}
void RightLegScreenView::stepIntegerPart(int delta)
{
    char s[16];
    touchgfx::Unicode::toUTF8(TextAreaRightLeg_calculatorBuffer, (uint8_t*)s, sizeof(s));
    s[sizeof(s) - 1] = '\0';

    if (s[0] == '\0' || (s[0] == '-' && s[1] == '\0') || (s[0] == '.' && s[1] == '\0'))
    {
        snprintf(s, sizeof(s), "0");
    }

    char* dot = nullptr;
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == '.')
        {
            dot = &s[i];
            break;
        }
    }

    char decimals[4] = {0};
    if (dot)
    {
        decimals[0] = '.';
        if (dot[1] != '\0') decimals[1] = dot[1];
        if (dot[2] != '\0') decimals[2] = dot[2];
        decimals[3] = '\0';
        *dot = '\0';
    }

    if (s[0] == '\0' || (s[0] == '-' && s[1] == '\0'))
    {
        snprintf(s, sizeof(s), "0");
    }

    int intPart = atoi(s);
    intPart += delta;

    if (intPart > 200) intPart = 200;
    if (intPart < -200) intPart = -200;

    char out[16];
    if (decimals[0] != '\0')
    {
        snprintf(out, sizeof(out), "%d%s", intPart, decimals);
    }
    else
    {
        snprintf(out, sizeof(out), "%d", intPart);
    }

    touchgfx::Unicode::fromUTF8((uint8_t*)out, TextAreaRightLeg_calculatorBuffer, TEXTAREARIGHTLEG_CALCULATOR_SIZE);
}

touchgfx::colortype RightLegScreenView::getColorCode(uint32_t hexRGB)
{
    uint8_t r = (hexRGB >> 16) & 0xFF;
    uint8_t g = (hexRGB >> 8)  & 0xFF;
    uint8_t b = (hexRGB)       & 0xFF;
    return touchgfx::Color::getColorFromRGB(r, g, b);
}
