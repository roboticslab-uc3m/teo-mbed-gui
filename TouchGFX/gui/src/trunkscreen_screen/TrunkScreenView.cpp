#include <gui/trunkscreen_screen/TrunkScreenView.hpp>
#include <gui/trunkscreen_screen/TrunkScreenPresenter.hpp>
#include <touchgfx/Unicode.hpp>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <touchgfx/Color.hpp>

extern "C"{
	#include "SerialProtocol.h"
	#include "stm32f7xx_hal.h"
	extern UART_HandleTypeDef huart1;
}

static const uint8_t PART_ID_TRUNK = 1;
static const int T_JOINT_COUNT = 2;
static const int MAX_INPUT_CHARS = 8;

//---------------MEMORIA CACHE PARA LIMITES Y NOMBRES -------------
static bool nameLoaded[2] = {false, false};
static char nameCache[2][32] = {{0}, {0}};
static bool limitsLoaded[2] = {false, false};
static float limitMinCache[2] = {-200.0f, -200.0f};
static float limitMaxCache[2] = { 200.0f,  200.0f};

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
TrunkScreenView::TrunkScreenView()
	: cbModalPos(this, &TrunkScreenView::onModalPosPressed),
      cbModalIdle(this, &TrunkScreenView::onModalIdlePressed)
{
}

void TrunkScreenView::setupScreen()
{
    TrunkScreenViewBase::setupScreen();
    numericKeyboardTrunk.setListener(this);

    modeWindowTrunk.setPosCallback(cbModalPos);
    modeWindowTrunk.setIdleCallback(cbModalIdle);
    modeWindowTrunk.close();

    mensajeACK.setVisible(false);
    mensajeACK.invalidate();
    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();
    mensajeLimitesTrunk.setVisible(false);
    mensajeLimitesTrunk.invalidate();

    BotonHomeTrunkJoint.setTouchable(false);
    BotonHomeTrunkJoint.setAlpha(100);
    BotonHomeTrunkJoint.invalidate();
    BotonIdleTrunkJoint.setTouchable(false);
    BotonIdleTrunkJoint.setAlpha(100);
    BotonIdleTrunkJoint.invalidate();
    Boton_mode_Trunk.setTouchable(false);
    Boton_mode_Trunk.setAlpha(100);
    Boton_mode_Trunk.invalidate();

    for(int i=0; i<2; i++)
    {
    	if(!nameLoaded[i])
    	{
        	sendRequest(GET_JOINT_NAME,   PART_ID_TRUNK, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointNameReceived(i, nameCache[i]);
    	}
    	if(!limitsLoaded[i])
    	{
        	sendRequest(GET_JOINT_LIMITS, PART_ID_TRUNK, i, 0.0f, nullptr, 0, nullptr);
    	}
    	else
    	{
    		onJointLimitsReceived(i, limitMinCache[i], limitMaxCache[i]);
    	}
    }
}

void TrunkScreenView::tearDownScreen()
{
    TrunkScreenViewBase::tearDownScreen();
}

//----------------------- TRUNK CONTROL-----------------------
void TrunkScreenView::BotonStopTrunkPressed()
{
    uint8_t reqId;
    if(sendRequest(STOP_PART, PART_ID_TRUNK, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<TrunkScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void TrunkScreenView::BotonIdleTrunkPressed()
{
    uint8_t reqId;
    if(sendRequest(IDLE_PART, PART_ID_TRUNK, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<TrunkScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void TrunkScreenView::BotonHomeTrunkPressed()
{
    uint8_t reqId;
    if(sendRequest(HOME_PART, PART_ID_TRUNK, 0, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<TrunkScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}

//----------------- JOINT CONTROL ---------------------
void TrunkScreenView::BotonHomeTrunkJointPressed()
{
    if (JointSelected < 0) return;
    uint8_t reqId;
    if(sendRequest(HOME_JOINT, PART_ID_TRUNK, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<TrunkScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }
}
void TrunkScreenView::BotonIdleTrunkjointPressed()
{
	if(JointSelected < 0) return;
    uint8_t reqId;

    if(sendRequest(IDLE_JOINT, PART_ID_TRUNK, (uint8_t)JointSelected, 0.0f, nullptr, 0, &reqId))
    {
        static_cast<TrunkScreenPresenter*>(presenter)->notifyCommandSent(reqId);
    }

    if (JointSelected < (int)currentJointModesVector.size() && currentJointModesVector[JointSelected] != nullptr)
    {
        *currentJointModesVector[JointSelected] = Mode::IDLE;
        updateColorButton(JointSelected, Mode::IDLE);
        ModeOfJoint(Mode::IDLE);
    }
}

//---------------------- BOTON RUN -------------------------------------
void TrunkScreenView::onOk()
{
	if(JointSelected < 0) return;

    if (mensajeLimitesTrunk.isVisible())
    {
    	mensajeLimitesTrunk.setVisible(false);
    	mensajeLimitesTrunk.invalidate();
    }

	float target = getCalculatorValue();

	if(jointLimitsReceived[JointSelected])
	{
        if (target < jointLimitMin[JointSelected] || target > jointLimitMax[JointSelected])
        {
            showLimitError();
            return;
        }
	}

    uint8_t reqId;

    if(sendRequest(MOVE_JOINT, PART_ID_TRUNK, (uint8_t)JointSelected, target, nullptr, 0, &reqId))
    {
        static_cast<TrunkScreenPresenter*>(presenter)->notifyMoveJointSent(reqId);
    }
}

//---------------- BOTON MODE --------------------
void TrunkScreenView::BotonModePressed()
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected) return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

	Mode currentMode=*currentJointModesVector[JointSelected];

	if(currentMode==Mode::POS) return;

	if (currentMode==Mode::HARDWAREFAULT)
	{
		modeWindowTrunk.openToIdle();
	}
	else
	{
		modeWindowTrunk.openToPos();
	}
}

//----------------- SELECCION DEL JOINT ---------------------------
void TrunkScreenView::onJoint0TPressed()
{
    JointSelected = 0;

    static_cast<TrunkScreenPresenter*>(presenter)->notifyJointSelected(0);

    BotonJoint0T.setPressed(true);
    BotonJoint1T.setPressed(false);
    BotonJoint0T.invalidate();
    BotonJoint1T.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint0.invalidate();
	NameJoint1.invalidate();

    BotonHomeTrunkJoint.setTouchable(true);
    BotonHomeTrunkJoint.setAlpha(255);
    BotonHomeTrunkJoint.invalidate();
    BotonIdleTrunkJoint.setTouchable(true);
    BotonIdleTrunkJoint.setAlpha(255);
    BotonIdleTrunkJoint.invalidate();
    Boton_mode_Trunk.setTouchable(true);
    Boton_mode_Trunk.setAlpha(255);
    Boton_mode_Trunk.invalidate();

    if (currentJointModesVector.size() > 0 && currentJointModesVector[0])
    {
    	ModeOfJoint(*currentJointModesVector[0]);
    }
}
void TrunkScreenView::onJoint1TPressed()
{
    JointSelected = 1;

    static_cast<TrunkScreenPresenter*>(presenter)->notifyJointSelected(1);

    BotonJoint0T.setPressed(false);
    BotonJoint1T.setPressed(true);
    BotonJoint0T.invalidate();
    BotonJoint1T.invalidate();

	NameJoint0.setColor(touchgfx::Color::getColorFromRGB(25, 101, 145));
	NameJoint1.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	NameJoint0.invalidate();
	NameJoint1.invalidate();

    BotonHomeTrunkJoint.setTouchable(true);
    BotonHomeTrunkJoint.setAlpha(255);
    BotonHomeTrunkJoint.invalidate();
    BotonIdleTrunkJoint.setTouchable(true);
    BotonIdleTrunkJoint.setAlpha(255);
    BotonIdleTrunkJoint.invalidate();
    Boton_mode_Trunk.setTouchable(true);
    Boton_mode_Trunk.setAlpha(255);
    Boton_mode_Trunk.invalidate();

    if (currentJointModesVector.size() > 1 && currentJointModesVector[1])
    {
    	ModeOfJoint(*currentJointModesVector[1]);
    }
}

//------------------- CALLBACK DEL MODAL -------------------
void TrunkScreenView::onModalPosPressed()
{
    applyModeToJoint(Mode::POS);

    if(JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::POS);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_TRUNK, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<TrunkScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}
void TrunkScreenView::onModalIdlePressed()
{
    applyModeToJoint(Mode::IDLE);

    if (JointSelected >= 0)
    {
        uint8_t mode_byte = static_cast<uint8_t>(Mode::IDLE);
        uint8_t reqId;

        if(sendRequest(SET_MODE, PART_ID_TRUNK, (uint8_t)JointSelected, 0.0f, &mode_byte, 1, &reqId))
        {
            static_cast<TrunkScreenPresenter*>(presenter)->notifyCommandSent(reqId);
        }
    }
}

void TrunkScreenView::applyModeToJoint(Mode newMode)
{
    if (JointSelected < 0) return;
    if (currentJointModesVector.size() <= (size_t)JointSelected) return;
    if (currentJointModesVector[JointSelected] == nullptr) return;

    *currentJointModesVector[JointSelected] = newMode;
    updateColorButton(JointSelected, newMode);
    ModeOfJoint(newMode);
}
void TrunkScreenView::ModeOfJoint(Mode currentMode)
{
	if(currentMode==Mode::POS)
	{
		numericKeyboardTrunk.setVisible(true);
		numericKeyboardTrunk.invalidate();
		Boton_mode_Trunk.setTouchable(false);
		Boton_mode_Trunk.setAlpha(128);
		Boton_mode_Trunk.invalidate();
	}
	else
	{
		numericKeyboardTrunk.setVisible(false);
		numericKeyboardTrunk.invalidate();
		Boton_mode_Trunk.setTouchable(true);
		Boton_mode_Trunk.setAlpha(255);
		Boton_mode_Trunk.invalidate();
	}
}

//------------------ RESPUESTAS DEL PC ----------------
void TrunkScreenView::onJointNameReceived(int joint_id, const char* name)
{
    if (joint_id<0 || joint_id>=T_JOINT_COUNT) return;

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
    default:
    	break;
    }
}
void TrunkScreenView::onJointLimitsReceived(int joint_id, float min_val, float max_val)
{
    if (joint_id<0 || joint_id>=T_JOINT_COUNT) return;

    limitMinCache[joint_id] = min_val;
    limitMaxCache[joint_id] = max_val;
    limitsLoaded[joint_id] = true;

    jointLimitMin[joint_id] = min_val;
    jointLimitMax[joint_id] = max_val;
    jointLimitsReceived[joint_id] = true;
}
void TrunkScreenView::onModesReceived(const uint8_t* modes, uint8_t count)
{
    for (uint8_t i=0; i<count && i<T_JOINT_COUNT; i++)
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
void TrunkScreenView::onEncodersReceived(const float* encoders, uint8_t count)
{
    if (JointSelected<0 || JointSelected>=(int)count) return;

    char texto[16];

    snprintf(texto, sizeof(texto), "%.2f", encoders[JointSelected]);
    touchgfx::Unicode::fromUTF8((uint8_t*)texto, TextAreaEncoderTBuffer, TEXTAREAENCODERT_SIZE);
    TextAreaEncoderT.invalidate();
}

//------------------- COLORES Y MENSAJES DE ERROR -----------------
void TrunkScreenView::onCommTimeout()
{
    for (int i = 0; i<T_JOINT_COUNT; i++)
    {
        nameLoaded[i]   = false;
        limitsLoaded[i] = false;
        jointLimitsReceived[i] = false;
    }
    showTimeout();
}
void TrunkScreenView::setEncoderBoxColor(uint32_t hexRGB)
{
    BoxEncoderT.setColor(getColorCode(hexRGB));
    BoxEncoderT.invalidate();
}

void TrunkScreenView::showLimitError()
{
	mensajeLimitesTrunk.setVisible(true);
	mensajeLimitesTrunk.invalidate();
}
void TrunkScreenView::showAckError()
{
    mensajeACK.setVisible(true);
    mensajeACK.invalidate();
}
void TrunkScreenView::showTimeout()
{
    numericKeyboardTrunk.setVisible(false);
    numericKeyboardTrunk.invalidate();
    mensajeTimeout.setVisible(true);
    mensajeTimeout.invalidate();
}

void TrunkScreenView::BotonOKAckPressed()
{
    mensajeACK.setVisible(false);
    mensajeACK.invalidate();

    mensajeTimeout.setVisible(false);
    mensajeTimeout.invalidate();

    mensajeLimitesTrunk.setVisible(false);
    mensajeLimitesTrunk.invalidate();
}

//-------------------- MODOS DE LOS JOINTS------------------------
void TrunkScreenView::setJointModes (const std::vector<Mode*>& modes)
{
	currentJointModesVector = modes;
	for(int i=0; i<T_JOINT_COUNT && i<(int)modes.size(); i++)
	{
    	if(modes[i]!=nullptr)
    	{
        	updateColorButton(i, *modes[i]);
    	}
	}
}
void TrunkScreenView::updateColorButton(int joint, Mode currentMode)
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
		BotonJoint0T.setBoxWithBorderColors(color,color,color,color);
		BotonJoint0T.invalidate();
		break;
	case 1:
		BotonJoint1T.setBoxWithBorderColors(color,color,color,color);
		BotonJoint1T.invalidate();
		break;
	default:
		break;
	}
}

//-------------------- NUMERIC KEYBOARD-----------------------------
void TrunkScreenView::onKeyPressed(char c)
{
	if(mensajeLimitesTrunk.isVisible())
	{
		mensajeLimitesTrunk.setVisible(false);
		mensajeLimitesTrunk.invalidate();
	}
    if ((c >= '0' && c <= '9') || c == '.' || c == '-')
    {
        addtoTextArea(c);
    }
}
void TrunkScreenView::onBackspace()
{
    backspaceTextArea();
}
void TrunkScreenView::onIncrease()
{
    stepIntegerPart(+1);
    TextAreaTrunk_calculator.invalidate();
}
void TrunkScreenView::onDecrease()
{
    stepIntegerPart(-1);
    TextAreaTrunk_calculator.invalidate();
}
float TrunkScreenView::getCalculatorValue()
{
	char target[16];
    touchgfx::Unicode::toUTF8(TextAreaTrunk_calculatorBuffer, (uint8_t*)target, sizeof(target));

    target[sizeof(target) - 1]= '\0';
    return (float)atof(target);
}
void TrunkScreenView::addtoTextArea(char c)
{
    int len = touchgfx::Unicode::strlen(TextAreaTrunk_calculatorBuffer);

    if (len == 1 && TextAreaTrunk_calculatorBuffer[0] == '0' && (c >= '0' && c <= '9'))
    {
        TextAreaTrunk_calculatorBuffer[0] = (touchgfx::Unicode::UnicodeChar)c;
        TextAreaTrunk_calculatorBuffer[1] = 0;
        TextAreaTrunk_calculator.invalidate();
        return;
    }

    if (c == '.')
    {
        for (int i = 0; i < len; i++)
        {
            if (TextAreaTrunk_calculatorBuffer[i] == '.')
            {
                return;
            }
        }
    }

    if (c == '-')
    {
        if (len == 1 && TextAreaTrunk_calculatorBuffer[0] == '0')
        {
            TextAreaTrunk_calculatorBuffer[0] = '-';
            TextAreaTrunk_calculatorBuffer[1] = 0;
            TextAreaTrunk_calculator.invalidate();
            return;
        }

        if (len == 1 && TextAreaTrunk_calculatorBuffer[0] == '-')
        {
            setTextAreaToZero();
            return;
        }

        if (TextAreaTrunk_calculatorBuffer[0] == '-')
        {
            for (int i = 0; i < len; i++)
            {
                TextAreaTrunk_calculatorBuffer[i] = TextAreaTrunk_calculatorBuffer[i + 1];
            }
            TextAreaTrunk_calculator.invalidate();
            return;
        }

        if (len < (TEXTAREATRUNK_CALCULATOR_SIZE - 1) && (len + 1) <= MAX_INPUT_CHARS)
        {
            for (int i = len; i >= 0; i--)
            {
                TextAreaTrunk_calculatorBuffer[i + 1] = TextAreaTrunk_calculatorBuffer[i];
            }
            TextAreaTrunk_calculatorBuffer[0] = '-';
            TextAreaTrunk_calculator.invalidate();
        }
        return;
    }

    if (len < (TEXTAREATRUNK_CALCULATOR_SIZE - 1) && len < MAX_INPUT_CHARS)
    {
        TextAreaTrunk_calculatorBuffer[len] = (touchgfx::Unicode::UnicodeChar)c;
        TextAreaTrunk_calculatorBuffer[len + 1] = 0;
        TextAreaTrunk_calculator.invalidate();
    }
}
void TrunkScreenView::backspaceTextArea()
{
    int len = touchgfx::Unicode::strlen(TextAreaTrunk_calculatorBuffer);

    if (len <= 1)
    {
        setTextAreaToZero();
        return;
    }

    TextAreaTrunk_calculatorBuffer[len - 1] = 0;

    if (TextAreaTrunk_calculatorBuffer[0] == '-' && TextAreaTrunk_calculatorBuffer[1] == 0)
    {
        setTextAreaToZero();
        return;
    }

    TextAreaTrunk_calculator.invalidate();
}
void TrunkScreenView::setTextAreaToZero()
{
    TextAreaTrunk_calculatorBuffer[0] = '0';
    TextAreaTrunk_calculatorBuffer[1] = 0;
    TextAreaTrunk_calculator.invalidate();
}
void TrunkScreenView::stepIntegerPart(int delta)
{
    char s[16];
    touchgfx::Unicode::toUTF8(TextAreaTrunk_calculatorBuffer, (uint8_t*)s, sizeof(s));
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
    touchgfx::Unicode::fromUTF8((uint8_t*)out, TextAreaTrunk_calculatorBuffer, TEXTAREATRUNK_CALCULATOR_SIZE);
}

touchgfx::colortype TrunkScreenView::getColorCode(uint32_t hexRGB)
{
    uint8_t r = (hexRGB >> 16) & 0xFF;
    uint8_t g = (hexRGB >> 8)  & 0xFF;
    uint8_t b = (hexRGB)       & 0xFF;
    return touchgfx::Color::getColorFromRGB(r, g, b);
}
