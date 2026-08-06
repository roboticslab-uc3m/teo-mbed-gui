#ifndef SERIALPROTOCOL_H
#define SERIALPROTOCOL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define UART_BUFFER_SIZE  256u
#define FRAME_MAX_SIZE (UART_BUFFER_SIZE + 2u)
#define START_BYTE '<'
#define END_BYTE '>'

#define MAX_PARTS 6u
#define MAX_JOINTS 16u
#define JOINT_NAME_MAX_LEN 48u

extern uint8_t request_id;

typedef enum {
	ACK = 0x01,
    MOVE_JOINT = 0x02,
    HOME_JOINT = 0x03,
    HOME_PART= 0x04,
    HOME_ROBOT = 0x05,
    IDLE_JOINT = 0x06,
    IDLE_PART = 0x07,
    IDLE_ROBOT = 0x08,
    STOP_PART = 0x09,
    STOP_ROBOT = 0x0A,
    GET_JOINT_NAME = 0x0B,
    READ_JOINT_NAME = 0x0C,
    READ_ENCODERS = 0x0D,
    READ_MODES = 0x0E,
    SET_MODE = 0x0F,
    GET_JOINT_FAULT = 0x10,
    READ_JOINT_FAULT = 0x11,
    GET_JOINT_LIMITS = 0x12,
    READ_JOINT_LIMITS = 0x13,
    SET_LANGUAGE = 0x14,
    SYNTHESIZE = 0x15,
	CHECK_MOTION =	0x16,
	GET_LANGUAGE = 0x17,
	GET_VOICE = 0x18,
	READ_LANGUAGE = 0x19,
	READ_VOICE = 0x1A,
	SET_VOICE = 0x1B,
} CommandCode;

typedef struct {
	uint8_t opCode;
	uint8_t request_id;
	uint8_t error_code;

	uint8_t part_id;
	uint8_t joint_id;

	uint8_t fault_code;

	float min_val;
	float max_val;

	char name[JOINT_NAME_MAX_LEN];
	uint8_t name_len;

	float encoders[MAX_JOINTS];
	uint8_t encoder_count;

	uint8_t modes[MAX_JOINTS];
	uint8_t mode_count;

	uint8_t motion_mask;

	char languages[8][32];
	uint8_t language_count;

	char voices[8][32];
	uint8_t voice_count;

} ResponseData;

uint16_t encodeRequest(uint8_t *MessageBytes, uint8_t opCode, uint8_t part_id, uint8_t joint_id, float target, uint8_t request_id, const uint8_t *extra, uint8_t extra_len);
uint8_t decodeResponse(const uint8_t *payload, uint16_t length, ResponseData *resp);

#ifdef __cplusplus
}
#endif

#endif // SERIAL_PROTOCOL_H
