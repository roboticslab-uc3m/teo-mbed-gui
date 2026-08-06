#include <gui/rightarmscreen_screen/RightArmScreenView.hpp>
#include <gui/rightarmscreen_screen/RightArmScreenPresenter.hpp>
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
static const uint8_t PART_ID_RA = 3;
static const int RA_JOINT_COUNT = 6;
static const int MAX_INPUT_CHARS = 8;

//-------------- MEMORIA CACHE PARA LIMITES Y NOMBRES ---------------
static bool nameLoaded[6] = {false, false, false, false, false, false};
static char nameCache[6][32] = {{0}, {0}, {0}, {0}, {0}, {0}};
static bool limitsLoaded[6] = {false, false, false, false, false, false};
static float limitMinCache[6] = {-200.0f, -200.0f, -200.0f, -200.0f, -200.0f, -200.0f};
static float limitMaxCache[6] = { 200.0f,  200.0f,  200.0f,  200.0f,  200.0f,  200.0f};

//-------------------- REQUEST----------------------------------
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
    	*sentReqId= reqId;
    }
    return true;
}

//---------------------SETUP SCREEN -----------------------------
RightArmScreenView::RightArmScreenView()
	: cbModalPos(this, &RightArmScreenView::onModalPosPressed),
	  cbModalIdle(this, &RightArmScreenView::onModalIdlePressed)
{
}

void RightArmScreenView::setupScreen()
{
    RightArmScreenViewBase::setupScreen();
    numericKeyboardRightArm.setListener(this);

    modeWindowRightArm.setPosCallback(cbModalPos);
    modeWindowRightArm.setIdleCallback(cbModalIdle);
    modeWindowRightArm.close();

    mensajeACK.setVisible(false);
    mensajeACK.invalidate();
    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();
    mensajeLimitesRA.setVisible(false);
    mensajeLimitesRA.invalidate();

    BotonHomeRAJoint.setTouchable(false);
    BotonHomeRAJoint.setAlpha(100);
    BotonHomeRAJoint.invalidate();
    BotonIdleRAJoint.setTouchable(false);
    BotonIdleRAJoint.setAlpha(100);
    BotonIdleRAJoint.invalidate();
    Boton_mode_right_arm.setTouchable(false);
    Boton_mode_right_arm.setAlpha(100);
    Boton_mode_right_arm.invalidate();

    for(int i=0; i<6; i++)
    {
    	if(!nameLoaded[i])
    	{
        	sendRequest(GET_JOINT_NAME, PART_ID_RA, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointNameReceived(i, nameCache[i]);
    	}
    	if(!limitsLoaded[i])
    	{
        	sendRequest(GET_JOINT_LIMITS, PART_ID_RA, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointLimitsReceived(i,limitMinCache[i], limitMaxCache[i]);
    	}
    }
}

void RightArmScreenView::tearDownScreen()
{
    RightArmScreenViewBase::tearDownScreen();
}

//------------------- RIGHT ARM CONTROL -----------------------
void RightArmScreenView::BotonStopRAPressed()
{
	uint8_t reqId;
    if(sendRequest(STOP_PART, PART_ID_RA, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void RightArmScreenView::BotonIdleRAPressed()
{
	uint8_t reqId;
    if(sendRequest(IDLE_PART, PART_ID_RA, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void RightArmScreenView::BotonHomeRAPressed()
{
	uint8_t reqId;
    if(sendRequest(HOME_PART, PART_ID_RA, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}

//---------------------- JOINT CONTROL -----------------------
void RightArmScreenView::BotonHomeRAJointPressed()
{
    if (JointSelected < 0) return;
    uint8_t reqId;
    if(sendRequest(HOME_JOINT, PART_ID_RA, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void RightArmScreenView::BotonIdleRAJointPressed()
{
    if (JointSelected < 0) return;
    uint8_t reqId;

    if(sendRequest(IDLE_JOINT, PART_ID_RA, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<RightArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }

    if (JointSelected < (int)currentJointModesVector.size() && currentJointModesVector[JointSelected] != nullptr)
    {
        *currentJointModesVector[JointSelected] = Mode::IDLE;
        updateColorButton(JointSelected, Mode::IDLE);
        ModeOfJoint(Mode::IDLE);
    }
}

//--------------------- BOTON RUN---------------------
void RightArmScreenView::onOk()
{
    if (JointSelected < 0) return;

    if (mensajeLimitesRA.isVisible())
    {
        mensajeLimitesRA.setVisible(false);
        mensajeLimitesRA.invalidate();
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

    if(sendRequest(MOVE_JOINT, PART_ID_RA, (uint8_t)JointSelected, target, nullptr, 0, &reqId))
    {
        static_cast<RightArmScreenPresenter*>(presenter)->notifyMoveJointSent(reqId);
    }
}

//------------------ BOTON MODE------------------------
void RightArmScreenView::BotonModePressed()
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected) return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

	Mode currentMode=*currentJointModesVector[JointSelected];

	if(currentMode==Mode::POS) return;

	if (currentMode==Mode::HARDWAREFAULT)
	{
		modeWindowRightArm.openToIdle();
	}
	else
	{
		modeWindowRightArm.openToPos();
	}
}

//------------------- SELECCION DEL JOINT -------------------
void RightArmScreenView::onJoint0RAPressed()
{
	JointSelected= 0;

    static_cast<RightArmScreenPresenter*>(presenter)->notifyJointSelected(0);

	BotonJoint0RA.setPressed(true);
	BotonJoint1RA.setPressed(false);
	BotonJoint2RA.setPressed(false);
	BotonJoint3RA.setPressed(false);
	BotonJoint4RA.setPressed(false);
	BotonJoint5RA.setPressed(false);
    BotonJoint0RA.invalidate();
    BotonJoint1RA.invalidate();
    BotonJoint2RA.invalidate();
	BotonJoint3RA.invalidate();
	BotonJoint4RA.invalidate();
	BotonJoint5RA.invalidate();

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

    BotonHomeRAJoint.setTouchable(true);
    BotonHomeRAJoint.setAlpha(255);
    BotonHomeRAJoint.invalidate();
    BotonIdleRAJoint.setTouchable(true);
    BotonIdleRAJoint.setAlpha(255);
    BotonIdleRAJoint.invalidate();
    Boton_mode_right_arm.setTouchable(true);
    Boton_mode_right_arm.setAlpha(255);
    Boton_mode_right_arm.invalidate();

    if (currentJointModesVector.size() > 0 && currentJointModesVector[0])
    {
    	ModeOfJoint(*currentJointModesVector[0]);
    }
}
void RightArmScreenView::onJoint1RAPressed()
{
	JointSelected= 1;

    static_cast<RightArmScreenPresenter*>(presenter)->notifyJointSelected(1);

	BotonJoint0RA.setPressed(false);
	BotonJoint1RA.setPressed(true);
	BotonJoint2RA.setPressed(false);
	BotonJoint3RA.setPressed(false);
	BotonJoint4RA.setPressed(false);
	BotonJoint5RA.setPressed(false);
    BotonJoint0RA.invalidate();
    BotonJoint1RA.invalidate();
    BotonJoint2RA.invalidate();
	BotonJoint3RA.invalidate();
	BotonJoint4RA.invalidate();
	BotonJoint5RA.invalidate();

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

    BotonHomeRAJoint.setTouchable(true);
    BotonHomeRAJoint.setAlpha(255);
    BotonHomeRAJoint.invalidate();
    BotonIdleRAJoint.setTouchable(true);
    BotonIdleRAJoint.setAlpha(255);
    BotonIdleRAJoint.invalidate();
    Boton_mode_right_arm.setTouchable(true);
    Boton_mode_right_arm.setAlpha(255);
    Boton_mode_right_arm.invalidate();

    if (currentJointModesVector.size() > 1 && currentJointModesVector[1])
    {
    	ModeOfJoint(*currentJointModesVector[1]);
    }
}
void RightArmScreenView::onJoint2RAPressed()
{
	JointSelected= 2;

    static_cast<RightArmScreenPresenter*>(presenter)->notifyJointSelected(2);

	BotonJoint0RA.setPressed(false);
	BotonJoint1RA.setPressed(false);
	BotonJoint2RA.setPressed(true);
	BotonJoint3RA.setPressed(false);
	BotonJoint4RA.setPressed(false);
	BotonJoint5RA.setPressed(false);
    BotonJoint0RA.invalidate();
    BotonJoint1RA.invalidate();
    BotonJoint2RA.invalidate();
	BotonJoint3RA.invalidate();
	BotonJoint4RA.invalidate();
	BotonJoint5RA.invalidate();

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

    BotonHomeRAJoint.setTouchable(true);
    BotonHomeRAJoint.setAlpha(255);
    BotonHomeRAJoint.invalidate();
    BotonIdleRAJoint.setTouchable(true);
    BotonIdleRAJoint.setAlpha(255);
    BotonIdleRAJoint.invalidate();
    Boton_mode_right_arm.setTouchable(true);
    Boton_mode_right_arm.setAlpha(255);
    Boton_mode_right_arm.invalidate();

    if (currentJointModesVector.size() > 2 && currentJointModesVector[2])
    {
    	ModeOfJoint(*currentJointModesVector[2]);
    }
}
void RightArmScreenView::onJoint3RAPressed()
{
	JointSelected= 3;

    static_cast<RightArmScreenPresenter*>(presenter)->notifyJointSelected(3);

	BotonJoint0RA.setPressed(false);
	BotonJoint1RA.setPressed(false);
	BotonJoint2RA.setPressed(false);
	BotonJoint3RA.setPressed(true);
	BotonJoint4RA.setPressed(false);
	BotonJoint5RA.setPressed(false);
    BotonJoint0RA.invalidate();
    BotonJoint1RA.invalidate();
    BotonJoint2RA.invalidate();
	BotonJoint3RA.invalidate();
	BotonJoint4RA.invalidate();
	BotonJoint5RA.invalidate();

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

    BotonHomeRAJoint.setTouchable(true);
    BotonHomeRAJoint.setAlpha(255);
    BotonHomeRAJoint.invalidate();
    BotonIdleRAJoint.setTouchable(true);
    BotonIdleRAJoint.setAlpha(255);
    BotonIdleRAJoint.invalidate();
    Boton_mode_right_arm.setTouchable(true);
    Boton_mode_right_arm.setAlpha(255);
    Boton_mode_right_arm.invalidate();

    if (currentJointModesVector.size() > 3 && currentJointModesVector[3])
    {
    	ModeOfJoint(*currentJointModesVector[3]);
    }
}
void RightArmScreenView::onJoint4RAPressed()
{
	JointSelected= 4;

    static_cast<RightArmScreenPresenter*>(presenter)->notifyJointSelected(4);

	BotonJoint0RA.setPressed(false);
	BotonJoint1RA.setPressed(false);
	BotonJoint2RA.setPressed(false);
	BotonJoint3RA.setPressed(false);
	BotonJoint4RA.setPressed(true);
	BotonJoint5RA.setPressed(false);
    BotonJoint0RA.invalidate();
    BotonJoint1RA.invalidate();
    BotonJoint2RA.invalidate();
	BotonJoint3RA.invalidate();
	BotonJoint4RA.invalidate();
	BotonJoint5RA.invalidate();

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

    BotonHomeRAJoint.setTouchable(true);
    BotonHomeRAJoint.setAlpha(255);
    BotonHomeRAJoint.invalidate();
    BotonIdleRAJoint.setTouchable(true);
    BotonIdleRAJoint.setAlpha(255);
    BotonIdleRAJoint.invalidate();
    Boton_mode_right_arm.setTouchable(true);
    Boton_mode_right_arm.setAlpha(255);
    Boton_mode_right_arm.invalidate();

    if (currentJointModesVector.size() > 4 && currentJointModesVector[4])
    {
    	ModeOfJoint(*currentJointModesVector[4]);
    }
}
void RightArmScreenView::onJoint5RAPressed()
{
	JointSelected= 5;

    static_cast<RightArmScreenPresenter*>(presenter)->notifyJointSelected(5);

	BotonJoint0RA.setPressed(false);
	BotonJoint1RA.setPressed(false);
	BotonJoint2RA.setPressed(false);
	BotonJoint3RA.setPressed(false);
	BotonJoint4RA.setPressed(false);
	BotonJoint5RA.setPressed(true);
    BotonJoint0RA.invalidate();
    BotonJoint1RA.invalidate();
    BotonJoint2RA.invalidate();
	BotonJoint3RA.invalidate();
	BotonJoint4RA.invalidate();
	BotonJoint5RA.invalidate();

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

    BotonHomeRAJoint.setTouchable(true);
    BotonHomeRAJoint.setAlpha(255);
    BotonHomeRAJoint.invalidate();
    BotonIdleRAJoint.setTouchable(true);
    BotonIdleRAJoint.setAlpha(255);
    BotonIdleRAJoint.invalidate();
    Boton_mode_right_arm.setTouchable(true);
    Boton_mode_right_arm.setAlpha(255);
    Boton_mode_right_arm.invalidate();

    if (currentJointModesVector.size() > 5 && currentJointModesVector[5])
    {
    	ModeOfJoint(*currentJointModesVector[5]);
    }
}

//------------------ CALLBACK DEL MODAL--------------------
void RightArmScreenView::onModalPosPressed()
{
    applyModeToJoint(Mode::POS);

    if (JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::POS);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_RA, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<RightArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}
void RightArmScreenView::onModalIdlePressed()
{
    applyModeToJoint(Mode::IDLE);

    if (JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::IDLE);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_RA, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<RightArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}


void RightArmScreenView::applyModeToJoint(Mode newMode)
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected)return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

    *currentJointModesVector[JointSelected] = newMode;
    updateColorButton(JointSelected, newMode);
    ModeOfJoint(newMode);
}
void RightArmScreenView::ModeOfJoint(Mode currentMode)
{
	if(currentMode==Mode::POS)
	{
		numericKeyboardRightArm.setVisible(true);
		numericKeyboardRightArm.invalidate();
		Boton_mode_right_arm.setTouchable(false);
		Boton_mode_right_arm.setAlpha(128);
		Boton_mode_right_arm.invalidate();
	}
	else
	{
		numericKeyboardRightArm.setVisible(false);
		numericKeyboardRightArm.invalidate();
		Boton_mode_right_arm.setTouchable(true);
		Boton_mode_right_arm.setAlpha(255);
		Boton_mode_right_arm.invalidate();
	}
}

//----------------- RESPONSES DEL PC --------------------
void RightArmScreenView::onJointNameReceived(int joint_id, const char* name)
{
    if (joint_id<0 || joint_id>=RA_JOINT_COUNT) return;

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
void RightArmScreenView::onJointLimitsReceived(int joint_id, float min_val, float max_val)
{
    if (joint_id<0 || joint_id>=RA_JOINT_COUNT) return;

    limitMinCache[joint_id] = min_val;
    limitMaxCache[joint_id] = max_val;
    limitsLoaded[joint_id] = true;

    jointLimitMin[joint_id] = min_val;
    jointLimitMax[joint_id] = max_val;
    jointLimitsReceived[joint_id] = true;
}
void RightArmScreenView::onModesReceived(const uint8_t* modes, uint8_t count)
{
    for (uint8_t i=0; i<count && i<RA_JOINT_COUNT; i++)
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
void RightArmScreenView::onEncodersReceived(const float* encoders, uint8_t count)
{
    if (JointSelected<0 || JointSelected>=(int)count) return;

    char texto[16];

    snprintf(texto, sizeof(texto), "%.2f", encoders[JointSelected]);
    touchgfx::Unicode::fromUTF8((uint8_t*)texto, TextAreaEncoderRABuffer, TEXTAREAENCODERRA_SIZE);
    TextAreaEncoderRA.invalidate();
}

//----------------- COLORES Y MENSAJES DE ERROR ---------------
void RightArmScreenView::onCommTimeout()
{
    for (int i=0; i<RA_JOINT_COUNT; i++)
    {
        nameLoaded[i]   = false;
        limitsLoaded[i] = false;
        jointLimitsReceived[i] = false;
    }
    showTimeout();
}
void RightArmScreenView::setEncoderBoxColor(uint32_t hexRGB)
{
    BoxEncoderRA.setColor(getColorCode(hexRGB));
    BoxEncoderRA.invalidate();
}

void RightArmScreenView::showLimitError()
{
	mensajeLimitesRA.setVisible(true);
	mensajeLimitesRA.invalidate();
}
void RightArmScreenView::showAckError()
{
    mensajeACK.setVisible(true);
    mensajeACK.invalidate();
}
void RightArmScreenView::showTimeout()
{
    numericKeyboardRightArm.setVisible(false);
    numericKeyboardRightArm.invalidate();
    mensajeTimeout.setVisible(true);
    mensajeTimeout.invalidate();
}

void RightArmScreenView::BotonOKAckPressed()
{
    mensajeACK.setVisible(false);
    mensajeACK.invalidate();

    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();

    mensajeLimitesRA.setVisible(false);
    mensajeLimitesRA.invalidate();
}

//-------------------- MODOS DE LOS JOINTS---------------
void RightArmScreenView::setJointModes (const std::vector<Mode*>& modes)
{
	currentJointModesVector = modes;
	for(int i=0; i<RA_JOINT_COUNT && i<(int)modes.size(); i++)
	{
		if(modes[i]!=nullptr)
		{
			updateColorButton(i, *modes[i]);
		}
	}
}
void RightArmScreenView::updateColorButton(int joint, Mode currentMode)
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
	{
		BotonJoint0RA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint0RA.invalidate();
		break;
	}
	case 1:
	{
		BotonJoint1RA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint1RA.invalidate();
		break;
	}
	case 2:
	{
		BotonJoint2RA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint2RA.invalidate();
		break;
	}
	case 3:
	{
		BotonJoint3RA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint3RA.invalidate();
		break;
	}
	case 4:
	{
		BotonJoint4RA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint4RA.invalidate();
		break;
	}
	case 5:
	{
		BotonJoint5RA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint5RA.invalidate();
		break;
	}
	default:
		break;
	}
}

//------------------- NUMERIC KEYBOARD -------------------
void RightArmScreenView::onKeyPressed(char c)
{
	if(mensajeLimitesRA.isVisible())
	{
		mensajeLimitesRA.setVisible(false);
		mensajeLimitesRA.invalidate();
	}
    if ((c >= '0' && c <= '9') || c == '.' || c == '-')
    {
        addtoTextArea(c);
    }
}
void RightArmScreenView::onBackspace()
{
    backspaceTextArea();
}
void RightArmScreenView::onIncrease()
{
    stepIntegerPart(+1);
    TextAreaRightArm_calculator.invalidate();
}
void RightArmScreenView::onDecrease()
{
    stepIntegerPart(-1);
    TextAreaRightArm_calculator.invalidate();
}
float RightArmScreenView::getCalculatorValue()
{
    char target[16];
    touchgfx::Unicode::toUTF8(TextAreaRightArm_calculatorBuffer, (uint8_t*)target, sizeof(target));

    target[sizeof(target) - 1] = '\0';
    return (float)atof(target);
}
void RightArmScreenView::addtoTextArea(char c)
{
    int len = touchgfx::Unicode::strlen(TextAreaRightArm_calculatorBuffer);

    if (len == 1 && TextAreaRightArm_calculatorBuffer[0] == '0' && (c >= '0' && c <= '9'))
    {
        TextAreaRightArm_calculatorBuffer[0] = (touchgfx::Unicode::UnicodeChar)c;
        TextAreaRightArm_calculatorBuffer[1] = 0;
        TextAreaRightArm_calculator.invalidate();
        return;
    }

    if (c == '.')
    {
        for (int i = 0; i < len; i++)
        {
            if (TextAreaRightArm_calculatorBuffer[i] == '.')
            {
                return;
            }
        }
    }

    if (c == '-')
    {
        if (len == 1 && TextAreaRightArm_calculatorBuffer[0] == '0')
        {
            TextAreaRightArm_calculatorBuffer[0] = '-';
            TextAreaRightArm_calculatorBuffer[1] = 0;
            TextAreaRightArm_calculator.invalidate();
            return;
        }

        if (len == 1 && TextAreaRightArm_calculatorBuffer[0] == '-')
        {
            setTextAreaToZero();
            return;
        }

        if (TextAreaRightArm_calculatorBuffer[0] == '-')
        {
            for (int i = 0; i < len; i++)
            {
                TextAreaRightArm_calculatorBuffer[i] = TextAreaRightArm_calculatorBuffer[i + 1];
            }
            TextAreaRightArm_calculator.invalidate();
            return;
        }

        if (len < (TEXTAREARIGHTARM_CALCULATOR_SIZE - 1) && (len + 1) <= MAX_INPUT_CHARS)
        {
            for (int i = len; i >= 0; i--)
            {
                TextAreaRightArm_calculatorBuffer[i + 1] = TextAreaRightArm_calculatorBuffer[i];
            }
            TextAreaRightArm_calculatorBuffer[0] = '-';
            TextAreaRightArm_calculator.invalidate();
        }
        return;
    }

    if (len < (TEXTAREARIGHTARM_CALCULATOR_SIZE - 1) && len < MAX_INPUT_CHARS)
    {
        TextAreaRightArm_calculatorBuffer[len] = (touchgfx::Unicode::UnicodeChar)c;
        TextAreaRightArm_calculatorBuffer[len + 1] = 0;
        TextAreaRightArm_calculator.invalidate();
    }
}
void RightArmScreenView::backspaceTextArea()
{
    int len = touchgfx::Unicode::strlen(TextAreaRightArm_calculatorBuffer);

    if (len <= 1)
    {
        setTextAreaToZero();
        return;
    }

    TextAreaRightArm_calculatorBuffer[len - 1] = 0;

    if (TextAreaRightArm_calculatorBuffer[0] == '-' && TextAreaRightArm_calculatorBuffer[1] == 0)
    {
        setTextAreaToZero();
        return;
    }

    TextAreaRightArm_calculator.invalidate();
}
void RightArmScreenView::setTextAreaToZero()
{
    TextAreaRightArm_calculatorBuffer[0] = '0';
    TextAreaRightArm_calculatorBuffer[1] = 0;
    TextAreaRightArm_calculator.invalidate();
}
void RightArmScreenView::stepIntegerPart(int delta)
{
    char s[16];
    touchgfx::Unicode::toUTF8(TextAreaRightArm_calculatorBuffer, (uint8_t*)s, sizeof(s));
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

    touchgfx::Unicode::fromUTF8((uint8_t*)out, TextAreaRightArm_calculatorBuffer, TEXTAREARIGHTARM_CALCULATOR_SIZE);
}

touchgfx::colortype RightArmScreenView::getColorCode(uint32_t hexRGB)
{
    uint8_t r = (hexRGB >> 16) & 0xFF;
    uint8_t g = (hexRGB >> 8)  & 0xFF;
    uint8_t b = (hexRGB)       & 0xFF;
    return touchgfx::Color::getColorFromRGB(r, g, b);
}
