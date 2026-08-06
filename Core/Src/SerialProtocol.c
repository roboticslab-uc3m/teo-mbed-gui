#include "SerialProtocol.h"
#include <string.h>

uint8_t request_id = 0;

uint16_t encodeRequest(uint8_t *MessageBytes, uint8_t opCode, uint8_t part_id, uint8_t joint_id, float target, uint8_t req_id, const uint8_t *extra, uint8_t extra_len)
{
    if (MessageBytes == NULL) return 0;

    uint16_t i = 0;
    MessageBytes[i++] = START_BYTE;
    MessageBytes[i++] = opCode;

    switch (opCode)
    {
    case MOVE_JOINT:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = joint_id;
        memcpy(&MessageBytes[i], &target, sizeof(float));
        i += sizeof(float);
        MessageBytes[i++] = req_id;
        break;

    case HOME_JOINT:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = joint_id;
        MessageBytes[i++] = req_id;
        break;

    case HOME_PART:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = req_id;
        break;

    case HOME_ROBOT:
        MessageBytes[i++] = req_id;
        break;

    case IDLE_JOINT:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = joint_id;
        MessageBytes[i++] = req_id;
        break;

    case IDLE_PART:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = req_id;
        break;

    case IDLE_ROBOT:
        MessageBytes[i++] = req_id;
        break;

    case STOP_PART:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = req_id;
        break;

    case STOP_ROBOT:
        MessageBytes[i++] = req_id;
        break;

    case GET_JOINT_NAME:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = joint_id;
        MessageBytes[i++] = req_id;
        break;

    case GET_JOINT_FAULT:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = joint_id;
        MessageBytes[i++] = req_id;
        break;

    case GET_JOINT_LIMITS:
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = joint_id;
        MessageBytes[i++] = req_id;
        break;

    case SET_MODE:
        if (extra == NULL || extra_len != 1) return 0;
        MessageBytes[i++] = part_id;
        MessageBytes[i++] = joint_id;
        MessageBytes[i++] = extra[0];
        MessageBytes[i++] = req_id;
        break;

    case SET_LANGUAGE:
        if (extra == NULL || extra_len == 0 || extra_len > 250) return 0;
        MessageBytes[i++] = extra_len;
        memcpy(&MessageBytes[i], extra, extra_len);
        i += extra_len;
        MessageBytes[i++] = req_id;
        break;

    case SET_VOICE:
        if (extra == NULL || extra_len == 0 || extra_len > 250) return 0;
        MessageBytes[i++] = extra_len;
        memcpy(&MessageBytes[i], extra, extra_len);
        i += extra_len;
        MessageBytes[i++] = req_id;
        break;

    case GET_LANGUAGE:
        MessageBytes[i++] = req_id;
        break;

    case GET_VOICE:
        MessageBytes[i++] = req_id;
        break;

    case SYNTHESIZE:
        if (extra == NULL || extra_len == 0 || extra_len > 250) return 0;
        MessageBytes[i++] = extra_len;
        memcpy(&MessageBytes[i], extra, extra_len);
        i += extra_len;
        MessageBytes[i++] = req_id;
        break;

    default:
        return 0;
    }

    MessageBytes[i++] = END_BYTE;
    return i;
}

uint8_t decodeResponse(const uint8_t *payload, uint16_t length, ResponseData *resp)
{
    if (payload == NULL || resp == NULL || length == 0) return 0;

    memset(resp, 0, sizeof(ResponseData));
    resp->opCode = payload[0];

    switch (resp->opCode)
    {
    case ACK:
    {
        if (length != 3) return 0;
        resp->error_code = payload[1];
        resp->request_id = payload[2];
        return 1;
    }

    case READ_JOINT_NAME:
    {
        if (length < 5) return 0;

        resp->part_id = payload[1];
        resp->joint_id = payload[2];
        uint8_t name_len = payload[3];

        if (length != (uint16_t)(4 + name_len + 1)) return 0;
        if (name_len >= sizeof(resp->name)) return 0;

        memcpy(resp->name, &payload[4], name_len);
        resp->name[name_len] = '\0';

        resp->name_len = name_len;
        resp->request_id = payload[4 + name_len];
        return 1;
    }

    case READ_ENCODERS:
    {
        if (length < 2) return 0;

        resp->part_id = payload[1];
        uint16_t encoder_bytes = length - 2;

        if ((encoder_bytes % 4) != 0) return 0;

        uint16_t n = encoder_bytes / 4;

        if (n > (sizeof(resp->encoders) / sizeof(float))) return 0;

        for (uint16_t k = 0; k < n; k++)
        {
        	memcpy(&resp->encoders[k], &payload[2 + k * 4], sizeof(float));
        }
        resp->encoder_count = (uint8_t)n;
        return 1;
    }

    case READ_MODES:
    {
        if (length < 2) return 0;

        resp->part_id = payload[1];
        uint16_t n = length - 2;

        if (n > sizeof(resp->modes)) return 0;

        memcpy(resp->modes, &payload[2], n);
        resp->mode_count = (uint8_t)n;
        return 1;
    }

    case CHECK_MOTION:
    {
        if (length != 3) return 0;
        resp->part_id = payload[1];
        resp->motion_mask = payload[2];
        return 1;
    }
    case READ_JOINT_FAULT:
    {
        if (length != 3) return 0;
        resp->fault_code = payload[1];
        resp->request_id = payload[2];
        return 1;
    }

    case READ_JOINT_LIMITS:
    {
        if (length != 12) return 0;

        resp->part_id = payload[1];
        resp->joint_id = payload[2];

        memcpy(&resp->min_val, &payload[3], sizeof(float));
        memcpy(&resp->max_val, &payload[7], sizeof(float));

        resp->request_id = payload[11];

        return 1;
    }

    case READ_LANGUAGE:
    {
        if (length < 2) return 0;

        uint8_t count = payload[1];

        if (count > 8) return 0;

        uint16_t pos = 2;
        for (uint8_t k = 0; k < count; k++)
        {
            if (pos >= length) return 0;

            uint8_t slen = payload[pos++];

            if (slen >= 32 || pos + slen > length) return 0;

            memcpy(resp->languages[k], &payload[pos], slen);
            resp->languages[k][slen] = '\0';
            pos += slen;
        }
        resp->language_count = count;
        return 1;
    }

    case READ_VOICE:
    {
        if (length < 2) return 0;
        uint8_t count = payload[1];
        if (count > 8) return 0;
        uint16_t pos = 2;
        for (uint8_t k = 0; k < count; k++)
        {
            if (pos >= length) return 0;
            uint8_t slen = payload[pos++];
            if (slen >= 32 || pos + slen > length) return 0;
            memcpy(resp->voices[k], &payload[pos], slen);
            resp->voices[k][slen] = '\0';
            pos += slen;
        }
        resp->voice_count = count;
        return 1;
    }


    default:
        return 0;
    }
}
