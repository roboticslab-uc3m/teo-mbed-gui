#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>
#include <gui/common/FanIO.hpp>
#include <gui/common/BotoneraIO.hpp>

extern "C" {
    #include "ResponseHandler.h"
}

static FanIO fanIO;
static BotoneraIO BotoneraIO;

Model::Model()
	: modelListener(0),
	  commTimeoutFired(false)
{}

//-----------------------------VENTILADORES-------------------------
void Model::requestFan1(bool on)
{
	fanIO.setFan1(on);
}
void Model::requestFan2(bool on)
{
	fanIO.setFan2(on);
}
void Model::requestFan3(bool on)
{
	fanIO.setFan3(on);
}

//---------------------------MOTORES BOTONERA-----------------------
void Model::requestHeadNeck(bool on)
{
	BotoneraIO.setHeadNeck(on);
}
void Model::requestHeadCPU(bool on)
{
	BotoneraIO.setHeadCPU(on);
}
void Model::requestLeftArm(bool on)
{
	BotoneraIO.setLeftArm(on);
}
void Model::requestArmsCPU(bool on)
{
	BotoneraIO.setArmsCPU(on);
}
void Model::requestRightArm(bool on)
{
	BotoneraIO.setRightArm(on);
}
void Model::requestLeftLeg(bool on)
{
	BotoneraIO.setLeftLeg(on);
}
void Model::requestLegsCPU(bool on)
{
	BotoneraIO.setLegsCPU(on);
}
void Model::requestRightLeg(bool on)
{
	BotoneraIO.setRightLeg(on);
}

//------------------------ RESPONSE HANDLER ------------------------
void Model::tick()
{
    if (modelListener == 0) return;

    if (FlagReadJointName)
    {
        FlagReadJointName = 0;
        for(uint8_t part=0; part<MAX_PARTS; part++)
        {
        	uint16_t mask = PendingJointNameMask[part];

        	if(mask==0) continue;
        	PendingJointNameMask[part]=0;

        	for(uint8_t joint=0; joint<MAX_JOINTS; joint++)
        	{
                if (mask&(uint16_t)(1u<<joint))
                {
                    modelListener->onJointNameReceived(part, joint, LastJointNames[part][joint]);
                }
        	}
        }
    }
    if (FlagReadJointLimits)
    {
        FlagReadJointLimits = 0;
        for (uint8_t part=0; part<MAX_PARTS; part++)
        {
            uint16_t mask = PendingJointLimitsMask[part];

            if (mask == 0) continue;
            PendingJointLimitsMask[part] = 0;

            for (uint8_t joint=0; joint<MAX_JOINTS; joint++)
            {
                if (mask&(uint16_t)(1u<<joint))
                {
                    modelListener->onJointLimitsReceived(part, joint, LastJointMins[part][joint], LastJointMaxs[part][joint]);
                }
            }
        }
    }
    if (FlagReadModes)
    {
        FlagReadModes = 0;
        commTimeoutFired = false;

        uint8_t mask = PendingModesPartMask;
        PendingModesPartMask = 0;

        for (uint8_t part=0; part<MAX_PARTS; part++)
        {
            if (mask&(uint8_t)(1u<<part))
            {
                modelListener->onModesReceived(part, (const uint8_t*)LastModesByPart[part], LastModeCountByPart[part]);
            }
        }
    }
    if (FlagReadEncoders)
    {
        FlagReadEncoders = 0;
        commTimeoutFired = false;

        uint8_t mask = PendingEncodersPartMask;
        PendingEncodersPartMask = 0;

        for (uint8_t part=0; part<MAX_PARTS; part++)
        {
            if (mask&(uint8_t)(1u<<part))
            {
                modelListener->onEncodersReceived(part, (const float*)LastEncodersByPart[part], LastEncoderCountByPart[part]);
            }
        }
    }
    if (FlagCheckMotion)
    {
        FlagCheckMotion = 0;
        commTimeoutFired = false;

        uint8_t mask = PendingMotionPartMask;
        PendingMotionPartMask = 0;

        for (uint8_t part=0; part<MAX_PARTS; part++)
        {
            if (mask&(uint8_t)(1u<<part))
            {
                modelListener->onCheckMotion(part, LastMotionMaskByPart[part]);
            }
        }
    }
    if (FlagReadJointFault)
    {
        FlagReadJointFault = 0;
        modelListener->onJointFaultReceived(LastFaultCode);
    }
    if (FlagAck)
    {
        FlagAck = 0;
        commTimeoutFired = false;
        modelListener->onAckReceived(LastAckErrorCode, LastRequestId);
    }
    if (FlagReadLanguage)
    {
        FlagReadLanguage = 0;
        modelListener->onLanguagesReceived((const char(*)[32])LastLanguages, LastLanguageCount);
    }
    if (FlagReadVoice)
    {
        FlagReadVoice = 0;
        modelListener->onVoicesReceived((const char(*)[32])LastVoices, LastVoiceCount);
    }

    modelListener->onTick();

    if (!commTimeoutFired && LastResponseTimeMs > 0)
    {
        extern uint32_t uwTick;
        if ((uwTick - LastResponseTimeMs) > COMM_TIMEOUT_MS)
        {
            commTimeoutFired = true;
            modelListener->onCommTimeout();
        }
    }
}
