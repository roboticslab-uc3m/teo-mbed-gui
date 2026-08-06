#include <gui/leftarmscreen_screen/LeftArmScreenView.hpp>
#include <gui/leftarmscreen_screen/LeftArmScreenPresenter.hpp>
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

static const uint8_t PART_ID_LA = 2;
static const int MAX_INPUT_CHARS = 8;
static const int LA_JOINT_COUNT = 6;

//------------- MEMORIA CACHE PARA LIMITES Y NOMBRES-------------------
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
LeftArmScreenView::LeftArmScreenView()
	: cbModalPos(this, &LeftArmScreenView::onModalPosPressed),
	  cbModalIdle(this, &LeftArmScreenView::onModalIdlePressed)
{
}

void LeftArmScreenView::setupScreen()
{
    LeftArmScreenViewBase::setupScreen();
    numericKeyboardLeftArm.setListener(this);

    modeWindowLeftArm.setPosCallback(cbModalPos);
    modeWindowLeftArm.setIdleCallback(cbModalIdle);
    modeWindowLeftArm.close();

    mensajeACK.setVisible(false);
    mensajeACK.invalidate();
    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();
    mensajeLimitesLA.setVisible(false);
    mensajeLimitesLA.invalidate();

    BotonHomeLAJoint.setTouchable(false);
    BotonHomeLAJoint.setAlpha(100);
    BotonHomeLAJoint.invalidate();
    BotonIdleLAJoint.setTouchable(false);
    BotonIdleLAJoint.setAlpha(100);
    BotonIdleLAJoint.invalidate();
    Boton_mode_left_arm.setTouchable(false);
    Boton_mode_left_arm.setAlpha(100);
    Boton_mode_left_arm.invalidate();

    for(int i=0; i<LA_JOINT_COUNT; i++)
    {
    	if(!nameLoaded[i])
    	{
        	sendRequest(GET_JOINT_NAME, PART_ID_LA, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointNameReceived(i, nameCache[i]);
    	}
    	if(!limitsLoaded[i])
    	{
        	sendRequest(GET_JOINT_LIMITS, PART_ID_LA, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointLimitsReceived(i, limitMinCache[i], limitMaxCache[i]);
    	}
    }
}

void LeftArmScreenView::tearDownScreen()
{
    LeftArmScreenViewBase::tearDownScreen();
}

//------------------- LEFT ARM CONTROL------------------
void LeftArmScreenView::BotonHomeLAPressed()
{
    uint8_t reqId;
    if(sendRequest(HOME_PART, PART_ID_LA, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<LeftArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void LeftArmScreenView::BotonIdleLAPressed()
{
	uint8_t reqId;
	if(sendRequest(IDLE_PART, PART_ID_LA, 0, 0.0f, nullptr, 0, &reqId))
	{
        static_cast<LeftArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
	}
}
void LeftArmScreenView::BotonStopLAPressed()
{
	uint8_t reqId;
	if(sendRequest(STOP_PART, PART_ID_LA, 0, 0.0f, nullptr, 0, &reqId))
	{
        static_cast<LeftArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
	}
}

//--------------------- JOINT CONTROL ----------------------------
void LeftArmScreenView::BotonHomeLAJointPressed()
{
    if (JointSelected < 0) return;
    uint8_t reqId;
	if(sendRequest(HOME_JOINT, PART_ID_LA, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
	{
        static_cast<LeftArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
	}
}
void LeftArmScreenView::BotonIdleLAJointPressed()
{
    if (JointSelected < 0) return;
    uint8_t reqId;

	if(sendRequest(IDLE_JOINT, PART_ID_LA, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
	{
        static_cast<LeftArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
	}

    if (JointSelected < (int)currentJointModesVector.size() && currentJointModesVector[JointSelected] != nullptr)
    {
        *currentJointModesVector[JointSelected] = Mode::IDLE;
        updateColorButton(JointSelected, Mode::IDLE);
        ModeOfJoint(Mode::IDLE);
    }
}

// ---------------- BOTON RUN -------------------------
void LeftArmScreenView::onOk()
{
    if (JointSelected < 0) return;

    if (mensajeLimitesLA.isVisible())
    {
    	mensajeLimitesLA.setVisible(false);
        mensajeLimitesLA.invalidate();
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

    if(    sendRequest(MOVE_JOINT, PART_ID_LA, (uint8_t)JointSelected, target, nullptr, 0, &reqId))
    {
        static_cast<LeftArmScreenPresenter*>(presenter)->notifyMoveJointSent(reqId);
    }
}

// --------------------- BOTON MODE -------------------------
void LeftArmScreenView::BotonModePressed()
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected) return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

	Mode currentMode=*currentJointModesVector[JointSelected];

	if(currentMode==Mode::POS) return;

	if (currentMode==Mode::HARDWAREFAULT)
	{
		modeWindowLeftArm.openToIdle();
	}
	else
	{
		modeWindowLeftArm.openToPos();
	}
}

// --------------- SELECCION DEL JOINT -----------------------
void LeftArmScreenView::onJoint0LAPressed()
{
	JointSelected= 0;

    static_cast<LeftArmScreenPresenter*>(presenter)->notifyJointSelected(0);

	BotonJoint0LA.setPressed(true);
	BotonJoint1LA.setPressed(false);
	BotonJoint2LA.setPressed(false);
	BotonJoint3LA.setPressed(false);
	BotonJoint4LA.setPressed(false);
	BotonJoint5LA.setPressed(false);
	BotonJoint0LA.invalidate();
	BotonJoint1LA.invalidate();
	BotonJoint2LA.invalidate();
	BotonJoint3LA.invalidate();
	BotonJoint4LA.invalidate();
	BotonJoint5LA.invalidate();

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

    BotonHomeLAJoint.setTouchable(true);
    BotonHomeLAJoint.setAlpha(255);
    BotonHomeLAJoint.invalidate();
    BotonIdleLAJoint.setTouchable(true);
    BotonIdleLAJoint.setAlpha(255);
    BotonIdleLAJoint.invalidate();
    Boton_mode_left_arm.setTouchable(true);
    Boton_mode_left_arm.setAlpha(255);
    Boton_mode_left_arm.invalidate();

    if (currentJointModesVector.size() > 0 && currentJointModesVector[0]!= nullptr)
    {
    	ModeOfJoint(*currentJointModesVector[0]);
    }
}
void LeftArmScreenView::onJoint1LAPressed()
{
	JointSelected= 1;

    static_cast<LeftArmScreenPresenter*>(presenter)->notifyJointSelected(1);

	BotonJoint0LA.setPressed(false);
	BotonJoint1LA.setPressed(true);
	BotonJoint2LA.setPressed(false);
	BotonJoint3LA.setPressed(false);
	BotonJoint4LA.setPressed(false);
	BotonJoint5LA.setPressed(false);
    BotonJoint0LA.invalidate();
    BotonJoint1LA.invalidate();
    BotonJoint2LA.invalidate();
	BotonJoint3LA.invalidate();
	BotonJoint4LA.invalidate();
	BotonJoint5LA.invalidate();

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

    BotonHomeLAJoint.setTouchable(true);
    BotonHomeLAJoint.setAlpha(255);
    BotonHomeLAJoint.invalidate();
    BotonIdleLAJoint.setTouchable(true);
    BotonIdleLAJoint.setAlpha(255);
    BotonIdleLAJoint.invalidate();
    Boton_mode_left_arm.setTouchable(true);
    Boton_mode_left_arm.setAlpha(255);
    Boton_mode_left_arm.invalidate();

    if (currentJointModesVector.size()>1 && currentJointModesVector[1]!= nullptr)
    {
    	ModeOfJoint(*currentJointModesVector[1]);
    }
}
void LeftArmScreenView::onJoint2LAPressed()
{
	JointSelected= 2;

    static_cast<LeftArmScreenPresenter*>(presenter)->notifyJointSelected(2);

	BotonJoint0LA.setPressed(false);
	BotonJoint1LA.setPressed(false);
	BotonJoint2LA.setPressed(true);
	BotonJoint3LA.setPressed(false);
	BotonJoint4LA.setPressed(false);
	BotonJoint5LA.setPressed(false);
    BotonJoint0LA.invalidate();
    BotonJoint1LA.invalidate();
    BotonJoint2LA.invalidate();
	BotonJoint3LA.invalidate();
	BotonJoint4LA.invalidate();
	BotonJoint5LA.invalidate();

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

    BotonHomeLAJoint.setTouchable(true);
    BotonHomeLAJoint.setAlpha(255);
    BotonHomeLAJoint.invalidate();
    BotonIdleLAJoint.setTouchable(true);
    BotonIdleLAJoint.setAlpha(255);
    BotonIdleLAJoint.invalidate();
    Boton_mode_left_arm.setTouchable(true);
    Boton_mode_left_arm.setAlpha(255);
    Boton_mode_left_arm.invalidate();

    if (currentJointModesVector.size() > 2 && currentJointModesVector[2]!= nullptr)
    {
    	ModeOfJoint(*currentJointModesVector[2]);
    }
}
void LeftArmScreenView::onJoint3LAPressed()
{
	JointSelected= 3;

    static_cast<LeftArmScreenPresenter*>(presenter)->notifyJointSelected(3);

	BotonJoint0LA.setPressed(false);
	BotonJoint1LA.setPressed(false);
	BotonJoint2LA.setPressed(false);
	BotonJoint3LA.setPressed(true);
	BotonJoint4LA.setPressed(false);
	BotonJoint5LA.setPressed(false);
    BotonJoint0LA.invalidate();
    BotonJoint1LA.invalidate();
    BotonJoint2LA.invalidate();
	BotonJoint3LA.invalidate();
	BotonJoint4LA.invalidate();
	BotonJoint5LA.invalidate();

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

    BotonHomeLAJoint.setTouchable(true);
    BotonHomeLAJoint.setAlpha(255);
    BotonHomeLAJoint.invalidate();
    BotonIdleLAJoint.setTouchable(true);
    BotonIdleLAJoint.setAlpha(255);
    BotonIdleLAJoint.invalidate();
    Boton_mode_left_arm.setTouchable(true);
    Boton_mode_left_arm.setAlpha(255);
    Boton_mode_left_arm.invalidate();

    if (currentJointModesVector.size() > 3 && currentJointModesVector[3]!= nullptr)
    {
    	ModeOfJoint(*currentJointModesVector[3]);
    }
}
void LeftArmScreenView::onJoint4LAPressed()
{
	JointSelected= 4;

    static_cast<LeftArmScreenPresenter*>(presenter)->notifyJointSelected(4);

	BotonJoint0LA.setPressed(false);
	BotonJoint1LA.setPressed(false);
	BotonJoint2LA.setPressed(false);
	BotonJoint3LA.setPressed(false);
	BotonJoint4LA.setPressed(true);
	BotonJoint5LA.setPressed(false);
    BotonJoint0LA.invalidate();
    BotonJoint1LA.invalidate();
    BotonJoint2LA.invalidate();
	BotonJoint3LA.invalidate();
	BotonJoint4LA.invalidate();
	BotonJoint5LA.invalidate();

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

    BotonHomeLAJoint.setTouchable(true);
    BotonHomeLAJoint.setAlpha(255);
    BotonHomeLAJoint.invalidate();
    BotonIdleLAJoint.setTouchable(true);
    BotonIdleLAJoint.setAlpha(255);
    BotonIdleLAJoint.invalidate();
    Boton_mode_left_arm.setTouchable(true);
    Boton_mode_left_arm.setAlpha(255);
    Boton_mode_left_arm.invalidate();

    if (currentJointModesVector.size() > 4 && currentJointModesVector[4]!= nullptr)
    {
    	ModeOfJoint(*currentJointModesVector[4]);
    }
}
void LeftArmScreenView::onJoint5LAPressed()
{
	JointSelected= 5;

    static_cast<LeftArmScreenPresenter*>(presenter)->notifyJointSelected(5);

	BotonJoint0LA.setPressed(false);
	BotonJoint1LA.setPressed(false);
	BotonJoint2LA.setPressed(false);
	BotonJoint3LA.setPressed(false);
	BotonJoint4LA.setPressed(false);
	BotonJoint5LA.setPressed(true);
    BotonJoint0LA.invalidate();
    BotonJoint1LA.invalidate();
    BotonJoint2LA.invalidate();
	BotonJoint3LA.invalidate();
	BotonJoint4LA.invalidate();
	BotonJoint5LA.invalidate();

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

    BotonHomeLAJoint.setTouchable(true);
    BotonHomeLAJoint.setAlpha(255);
    BotonHomeLAJoint.invalidate();
    BotonIdleLAJoint.setTouchable(true);
    BotonIdleLAJoint.setAlpha(255);
    BotonIdleLAJoint.invalidate();
    Boton_mode_left_arm.setTouchable(true);
    Boton_mode_left_arm.setAlpha(255);
    Boton_mode_left_arm.invalidate();

    if (currentJointModesVector.size() > 5 && currentJointModesVector[5]!= nullptr)
    {
    	ModeOfJoint(*currentJointModesVector[5]);
    }
}

//----------------- CALLBACK DEL MODAL -------------------
void LeftArmScreenView::onModalPosPressed()
{
    applyModeToJoint(Mode::POS);

    if (JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::POS);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_LA, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<LeftArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}
void LeftArmScreenView::onModalIdlePressed()
{
    applyModeToJoint(Mode::IDLE);

    if (JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::IDLE);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_LA, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<LeftArmScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}

void LeftArmScreenView::applyModeToJoint(Mode newMode)
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected) return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

    *currentJointModesVector[JointSelected] = newMode;
    updateColorButton(JointSelected, newMode);
    ModeOfJoint(newMode);
}
void LeftArmScreenView::ModeOfJoint(Mode currentMode)
{
	if(currentMode==Mode::POS)
	{
		numericKeyboardLeftArm.setVisible(true);
		numericKeyboardLeftArm.invalidate();
		Boton_mode_left_arm.setTouchable(false);
		Boton_mode_left_arm.setAlpha(128);
		Boton_mode_left_arm.invalidate();
	}
	else
	{
		numericKeyboardLeftArm.setVisible(false);
		numericKeyboardLeftArm.invalidate();
		Boton_mode_left_arm.setTouchable(true);
		Boton_mode_left_arm.setAlpha(255);
		Boton_mode_left_arm.invalidate();
	}
}

//---------------------- RESPONSES DEL PC ----------------------
void LeftArmScreenView::onJointNameReceived(int joint_id, const char* name)
{
    if (joint_id < 0 || joint_id > LA_JOINT_COUNT) return;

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
void LeftArmScreenView::onJointLimitsReceived(int joint_id, float min_val, float max_val)
{
    if (joint_id < 0 || joint_id > LA_JOINT_COUNT) return;

    limitMinCache[joint_id] = min_val;
    limitMaxCache[joint_id] = max_val;
    limitsLoaded[joint_id] = true;

    jointLimitMin[joint_id] = min_val;
    jointLimitMax[joint_id] = max_val;
    jointLimitsReceived[joint_id] = true;
}
void LeftArmScreenView::onModesReceived(const uint8_t* modes, uint8_t count)
{
    for (uint8_t i=0; i<count && i<LA_JOINT_COUNT; i++)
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
void LeftArmScreenView::onEncodersReceived(const float* encoders, uint8_t count)
{
    if (JointSelected<0 || JointSelected>=(int)count) return;

    char texto[16];

    snprintf(texto, sizeof(texto), "%.2f", encoders[JointSelected]);
    touchgfx::Unicode::fromUTF8((const uint8_t*)texto, TextAreaEncoderLABuffer, TEXTAREAENCODERLA_SIZE);
    TextAreaEncoderLA.invalidate();
}

//-------------------- COLORES Y MENSAJES DE ERROR -----------------------
void LeftArmScreenView::onCommTimeout()
{
    for (int i=0; i<LA_JOINT_COUNT; i++)
    {
        nameLoaded[i]= false;
        limitsLoaded[i] = false;
        jointLimitsReceived[i] = false;
    }
    showTimeout();
}
void LeftArmScreenView::setEncoderBoxColor(uint32_t hexRGB)
{
    BoxEncoderLA.setColor(getColorCode(hexRGB));
    BoxEncoderLA.invalidate();
}

void LeftArmScreenView::showLimitError()
{
	mensajeLimitesLA.setVisible(true);
	mensajeLimitesLA.invalidate();
}
void LeftArmScreenView::showAckError()
{
    mensajeACK.setVisible(true);
    mensajeACK.invalidate();
}
void LeftArmScreenView::showTimeout()
{
    numericKeyboardLeftArm.setVisible(false);
    numericKeyboardLeftArm.invalidate();
    mensajeTimeout.setVisible(true);
    mensajeTimeout.invalidate();
}

void LeftArmScreenView::BotonOKAckPressed()
{
    mensajeACK.setVisible(false);
    mensajeACK.invalidate();

    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();

    mensajeLimitesLA.setVisible(false);
    mensajeLimitesLA.invalidate();
}
//-------------------- MODOS DE LOS JOINTS ------------------------
void LeftArmScreenView::setJointModes (const std::vector<Mode*>& modes)
{
	currentJointModesVector = modes;
	for(int i=0; i<LA_JOINT_COUNT  && i < (int)modes.size(); i++)
	{
		if(modes[i]!=nullptr)
		{
			updateColorButton(i, *modes[i]);
		}
	}
}
void LeftArmScreenView::updateColorButton(int joint, Mode currentMode)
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
    case Mode:: STANDBY:
    	color= getColorCode(0xBFBFBF);
    	break;
	default:
		color=getColorCode(0xFFFFFF);
		break;
	}

	switch(joint)
	{
	case 0:
		BotonJoint0LA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint0LA.invalidate();
		break;
	case 1:
		BotonJoint1LA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint1LA.invalidate();
		break;
	case 2:
		BotonJoint2LA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint2LA.invalidate();
		break;
	case 3:
		BotonJoint3LA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint3LA.invalidate();
		break;
	case 4:
		BotonJoint4LA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint4LA.invalidate();
		break;
	case 5:
		BotonJoint5LA.setBoxWithBorderColors(color,color,color,color);
		BotonJoint5LA.invalidate();
		break;
	default:
		break;
	}
}

//------------------ NUMERIC KEYBOARD --------------------------
void LeftArmScreenView::onKeyPressed(char c)
{
	if(mensajeLimitesLA.isVisible())
	{
		mensajeLimitesLA.setVisible(false);
		mensajeLimitesLA.invalidate();
	}
	if ((c >= '0' && c <= '9') || c == '.' || c == '-')
	{
		addtoTextArea(c);
	}
}
void LeftArmScreenView::onBackspace()
{
    backspaceTextArea();
}
void LeftArmScreenView::onIncrease()
{
	stepIntegerPart(+1);
	TextAreaLeftArm_calculator.invalidate();
}
void LeftArmScreenView::onDecrease()
{
	stepIntegerPart(-1);
	TextAreaLeftArm_calculator.invalidate();
}
float LeftArmScreenView::getCalculatorValue()
{
    char target[16];
    touchgfx::Unicode::toUTF8(TextAreaLeftArm_calculatorBuffer, (uint8_t*)target, sizeof(target));

    target[sizeof(target) - 1] = '\0';
    return (float)atof(target);
}
void LeftArmScreenView::addtoTextArea(char c)
{
	int len=touchgfx::Unicode::strlen(TextAreaLeftArm_calculatorBuffer);

	//reemplazar el 0 del defecto por el nuevo numero
	if(len==1 && TextAreaLeftArm_calculatorBuffer[0]=='0'&& (c >= '0' && c <= '9'))
	{
		TextAreaLeftArm_calculatorBuffer[0] = (touchgfx::Unicode::UnicodeChar)c;
		TextAreaLeftArm_calculatorBuffer[1] = 0;
		TextAreaLeftArm_calculator.invalidate();
		return;
	}
	//comprobar que solo haya 1 coma
	if (c == '.')
	{
		for (int i = 0; i < len; i++)
		{
	        if (TextAreaLeftArm_calculatorBuffer[i] == '.')
	        {
	        	return;
	        }
	    }
	 }
	//comprobar que solo haya un signo - y que este al principio
	if(c == '-')
	{
		    if (len == 1 && TextAreaLeftArm_calculatorBuffer[0] == '0')
		    {
		    	TextAreaLeftArm_calculatorBuffer[0] = '-';
		    	TextAreaLeftArm_calculatorBuffer[1] = 0;
		    	TextAreaLeftArm_calculator.invalidate();
		        return;
		    }
		    if (len == 1 && TextAreaLeftArm_calculatorBuffer[0] == '-')
		    {
		        setTextAreaToZero();
		        return;
		    }
		    if (TextAreaLeftArm_calculatorBuffer[0] == '-')
		    {
		        for (int i = 0; i < len; i++)
		        {
		        	TextAreaLeftArm_calculatorBuffer[i] = TextAreaLeftArm_calculatorBuffer[i + 1];
		        }
		        TextAreaLeftArm_calculator.invalidate();
		        return;
		    }
	        // Si no empieza con '-', lo ponemos delante (si cabe y si no excede el máximo)
	        if (len < (TEXTAREALEFTARM_CALCULATOR_SIZE - 1) && (len + 1) <= MAX_INPUT_CHARS)
	        {
	            for (int i = len; i >= 0; i--)
	            {
	                TextAreaLeftArm_calculatorBuffer[i + 1] = TextAreaLeftArm_calculatorBuffer[i];
	            }
	            TextAreaLeftArm_calculatorBuffer[0] = '-';
	            TextAreaLeftArm_calculator.invalidate();
	        }
	        return;
	}
	//añadir caracter si hay sitio
    if (len < (TEXTAREALEFTARM_CALCULATOR_SIZE - 1) && len < MAX_INPUT_CHARS)
    {
        TextAreaLeftArm_calculatorBuffer[len] = (touchgfx::Unicode::UnicodeChar)c;
        TextAreaLeftArm_calculatorBuffer[len + 1] = 0;
        TextAreaLeftArm_calculator.invalidate();
    }
}
void LeftArmScreenView::backspaceTextArea()
{
    int len = touchgfx::Unicode::strlen(TextAreaLeftArm_calculatorBuffer);
    //si hay 1 o 0 caracteres
    if (len <= 1)
    {
        setTextAreaToZero();
        return;
    }
    //borrar el ultimo caracter
    TextAreaLeftArm_calculatorBuffer[len - 1] = 0;
    //si solo queda '-'
    if (TextAreaLeftArm_calculatorBuffer[0] == '-' && TextAreaLeftArm_calculatorBuffer[1] == 0)
    {
        setTextAreaToZero();
        return;
    }
    TextAreaLeftArm_calculator.invalidate();
}
void LeftArmScreenView::setTextAreaToZero()
{
	TextAreaLeftArm_calculatorBuffer[0] = '0';
	TextAreaLeftArm_calculatorBuffer[1] = 0;
	TextAreaLeftArm_calculator.invalidate();
}
void LeftArmScreenView::stepIntegerPart(int delta)
{
    char s[16];
    touchgfx::Unicode::toUTF8(TextAreaLeftArm_calculatorBuffer, (uint8_t*)s, sizeof(s));
    s[sizeof(s) - 1] = '\0';

    // Casos raros: "", "-", "." => "0"
    if (s[0] == '\0' || (s[0] == '-' && s[1] == '\0') || (s[0] == '.' && s[1] == '\0'))
    {
        snprintf(s, sizeof(s), "0");
    }

    // Buscar el punto
    char* dot = nullptr;
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == '.')
        {
            dot = &s[i];
            break;
        }
    }

    // Guardar decimales (máximo ".xx" o "." si el usuario lo dejó así)
    char decimals[4] = {0}; // ".", ".0", ".00"
    if (dot)
    {
        decimals[0] = '.';
        if (dot[1] != '\0') decimals[1] = dot[1];
        if (dot[2] != '\0') decimals[2] = dot[2];
        decimals[3] = '\0';

        *dot = '\0'; // cortar parte entera
    }

    // Si la parte entera queda vacía o solo "-" => "0"
    if (s[0] == '\0' || (s[0] == '-' && s[1] == '\0'))
    {
        snprintf(s, sizeof(s), "0");
    }

    // Sumamos/restamos 1 al entero
    int intPart = atoi(s);
    intPart += delta;

    // Clamp aproximado [-200..200]
    if (intPart > 200) intPart = 200;
    if (intPart < -200) intPart = -200;

    // Reconstruir: entero + mismos decimales (capados a 2)
    char out[16];
    if (decimals[0] != '\0')
    {
        snprintf(out, sizeof(out), "%d%s", intPart, decimals);
    }
    else
    {
        snprintf(out, sizeof(out), "%d", intPart);
    }

    touchgfx::Unicode::fromUTF8((uint8_t*)out, TextAreaLeftArm_calculatorBuffer, TEXTAREALEFTARM_CALCULATOR_SIZE);
}

touchgfx::colortype LeftArmScreenView::getColorCode(uint32_t hexRGB)
{
    uint8_t r = (hexRGB >> 16) & 0xFF;
    uint8_t g = (hexRGB >> 8)  & 0xFF;
    uint8_t b = (hexRGB)       & 0xFF;
    return touchgfx::Color::getColorFromRGB(r, g, b);
}
