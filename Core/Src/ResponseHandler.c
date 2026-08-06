#include "ResponseHandler.h"
#include <string.h>

volatile uint8_t FlagAck = 0;
volatile uint8_t FlagReadJointName = 0;
volatile uint8_t FlagReadJointLimits = 0;
volatile uint8_t FlagReadModes = 0;
volatile uint8_t FlagReadJointFault = 0;
volatile uint8_t FlagReadLanguage = 0;
volatile uint8_t FlagReadVoice = 0;
volatile uint8_t FlagReadEncoders  = 0;
volatile uint8_t FlagCheckMotion   = 0;

volatile uint8_t LastAckErrorCode = 0;
volatile uint8_t LastRequestId = 0;

char LastJointNames[MAX_PARTS][MAX_JOINTS][JOINT_NAME_MAX_LEN] = {{{0}}};
volatile uint16_t PendingJointNameMask[MAX_PARTS] = {0};

volatile float LastJointMins[MAX_PARTS][MAX_JOINTS] = {{0}};
volatile float LastJointMaxs[MAX_PARTS][MAX_JOINTS] = {{0}};
volatile uint16_t PendingJointLimitsMask[MAX_PARTS] = {0};

volatile uint8_t LastModesByPart[MAX_PARTS][MAX_JOINTS] = {{0}};
volatile uint8_t LastModeCountByPart[MAX_PARTS] = {0};
volatile uint8_t PendingModesPartMask = 0;

volatile float LastEncodersByPart[MAX_PARTS][MAX_JOINTS] = {{0}};
volatile uint8_t LastEncoderCountByPart[MAX_PARTS] = {0};
volatile uint8_t PendingEncodersPartMask = 0;

volatile uint8_t LastMotionMaskByPart[MAX_PARTS] = {0};
volatile uint8_t PendingMotionPartMask = 0;

char LastLanguages[8][32] = {{0}};
volatile uint8_t LastLanguageCount = 0;

char LastVoices[8][32] = {{0}};
volatile uint8_t LastVoiceCount = 0;

volatile uint8_t LastFaultCode = 0;
volatile uint32_t LastResponseTimeMs = 0;
