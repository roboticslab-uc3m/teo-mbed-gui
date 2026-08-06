#ifndef RESPONSEHANDLER_H
#define RESPONSEHANDLER_H

#include <stdint.h>
#include "SerialProtocol.h"

#ifdef __cplusplus
extern "C" {
#endif

//flags
extern volatile uint8_t FlagAck;
extern volatile uint8_t FlagReadJointName;
extern volatile uint8_t FlagReadJointLimits;
extern volatile uint8_t FlagReadModes;
extern volatile uint8_t FlagReadEncoders;
extern volatile uint8_t FlagReadJointFault;
extern volatile uint8_t FlagCheckMotion;
extern volatile uint8_t FlagReadLanguage;
extern volatile uint8_t FlagReadVoice;

//variables globales
extern volatile uint8_t LastAckErrorCode;
extern volatile uint8_t LastRequestId;

extern char LastJointNames[MAX_PARTS][MAX_JOINTS][JOINT_NAME_MAX_LEN];
extern volatile uint16_t PendingJointNameMask[MAX_PARTS];

extern volatile float LastJointMins[MAX_PARTS][MAX_JOINTS];
extern volatile float LastJointMaxs[MAX_PARTS][MAX_JOINTS];
extern volatile uint16_t PendingJointLimitsMask[MAX_PARTS];

extern volatile uint8_t LastModesByPart[MAX_PARTS][MAX_JOINTS];
extern volatile uint8_t LastModeCountByPart[MAX_PARTS];
extern volatile uint8_t PendingModesPartMask;

extern volatile float LastEncodersByPart[MAX_PARTS][MAX_JOINTS];
extern volatile uint8_t LastEncoderCountByPart[MAX_PARTS];
extern volatile uint8_t PendingEncodersPartMask;

extern volatile uint8_t LastMotionMaskByPart[MAX_PARTS];
extern volatile uint8_t PendingMotionPartMask;

extern char LastLanguages[8][32];
extern volatile uint8_t LastLanguageCount;

extern char LastVoices[8][32];
extern volatile uint8_t LastVoiceCount;

extern volatile uint8_t LastFaultCode;
extern volatile uint32_t LastResponseTimeMs;

#ifdef __cplusplus
}
#endif

#endif // RESPONSEHANDLER_H
