import struct
from enum import IntEnum

TIMEOUT_READ = 2.0

Start_byte = b"<"
End_byte = b">"

class Code(IntEnum):
    ACK = 0x01 #in
    MOVE_JOINT = 0x02 #out
    HOME_JOINT = 0x03 #out
    HOME_PART= 0x04 #out
    HOME_ROBOT = 0x05 #out
    IDLE_JOINT = 0x06 #out
    IDLE_PART = 0x07 #out
    IDLE_ROBOT = 0x08 #out
    STOP_PART = 0x09 #out
    STOP_ROBOT = 0x0A #out
    GET_JOINT_NAME = 0x0B #out
    READ_JOINT_NAME = 0x0C #in
    READ_ENCODERS = 0x0D #in
    READ_MODES = 0x0E #in
    SET_MODE = 0x0F #out
    GET_JOINT_FAULT = 0x10 #out
    READ_JOINT_FAULT = 0x11 #in
    GET_JOINT_LIMITS = 0x12 #out
    READ_JOINT_LIMITS = 0x13 #in
    SET_LANGUAGE = 0x14 #out
    SYNTHESIZE = 0x15 #out
    CHECK_MOTION = 0x16 #in
    GET_LANGUAGE = 0x17 #out
    GET_VOICE = 0x18 #out
    READ_LANGUAGE = 0x19 #in
    READ_VOICE = 0x1A #in
    SET_VOICE = 0X1B #out

def buildFrame(msg: bytes) ->bytes:
    return Start_byte + msg + End_byte

#--------- ENCODE RESPONSES ------------
def encodeResponse(data: tuple) -> bytes:

    if not isinstance (data, tuple):
        raise TypeError("Input is not a Tuple")
    if len(data) == 0:
        raise ValueError("Empty tuple")

    Msg_code = data[0]

    match Msg_code:
        case "ACK":
            if len(data) != 3:
                raise ValueError("Format: ('ACK', error_code, request_id)")

            error_code = data[1]
            request_id = data[2]

            msg = struct.pack("<BBB", Code.ACK, error_code, request_id)

        case "READ_JOINT_NAME":
            if len(data) != 5:
                raise ValueError("Format: ('READ_JOINT_NAME', joint_id, name, request_id)")

            part_id = data[1]
            joint_id = data[2]
            name = data[3]
            request_id = data[4]

            if not isinstance(name, str):
                raise TypeError("Name must be a string")

            name_bytes = name.encode("utf-8")

            if len(name_bytes) > 47:
                name_bytes = name_bytes[:47]

            msg = struct.pack("<BBBB", Code.READ_JOINT_NAME, part_id, joint_id, len(name_bytes)) + name_bytes + struct.pack("<B", request_id)

        case "READ_ENCODERS":
            if len(data) != 3:
                raise ValueError("Format: ('READ_ENCODERS', part_id, encoder_list)")

            part_id = data[1]
            encoders = data[2]

            if not isinstance(encoders, (list, tuple)):
                raise TypeError("The encoder list must be a list or tuple")

            msg = struct.pack("<BB", Code.READ_ENCODERS, part_id)

            for value in encoders:
                msg += struct.pack("<f", float(value))

        case "READ_MODES":
            if len(data) != 3:
                raise ValueError("Format: ('READ_MODES', part_id, mode_list)")

            part_id = data[1]
            modes = data[2]

            if not isinstance(modes, (list, tuple)):
                raise TypeError("The mode list must be a list or tuple")

            msg = struct.pack("<BB", Code.READ_MODES, part_id)

            for mode in modes:
                msg += struct.pack("<B", mode)

        case "READ_JOINT_FAULT":
            if len(data) != 3:
                raise ValueError("Format: ('READ_JOINT_FAULT', fault_code, request_id)")

            fault_code = data[1]
            request_id = data[2]

            msg = struct.pack("<BBB", Code.READ_JOINT_FAULT, fault_code, request_id)

        case "READ_JOINT_LIMITS":
            if len(data) != 6:
                raise ValueError("Formato: ('READ_JOINT_LIMITS', min_value, max_value, request_id)")


            part_id = data[1]
            joint_id = data[2]
            min_value = data[3]
            max_value = data[4]
            request_id = data[5]

            msg = struct.pack("<BBBffB", Code.READ_JOINT_LIMITS, part_id, joint_id, min_value, max_value, request_id)

        case "CHECK_MOTION":
            if len(data) != 3:
                raise ValueError("Format: ('CHECK_MOTION', part_id, mask)")

            part_id = data[1]
            mask = data[2]

            msg = struct.pack("<BBB", Code.CHECK_MOTION, part_id, mask)

        case "READ_LANGUAGE":
            if len(data) != 3:
                raise ValueError("Format: ('READ_LANGUAGE', languages_tuple, request_id)")

            languages = data[1]
            request_id = data[2]

            if not isinstance(languages, tuple):
                raise TypeError("Languages must be a tuple")

            if len(languages) > 255:
                raise ValueError("Too many languages")

            msg = struct.pack("<BB", Code.READ_LANGUAGE, len(languages))

            for language in languages:
                if not isinstance(language, str):
                    raise TypeError("Each language must be string")

                language_bytes = language.encode("utf-8")

                if len(language_bytes) > 255:
                    raise ValueError("Language is too long")

                msg += struct.pack("<B", len(language_bytes)) + language_bytes

            msg += struct.pack("<B", request_id)

        case "READ_VOICE":
            if len(data) != 3:
                raise ValueError("Format: ('READ_VOICE', voices_tuple, request_id)")

            voices = data[1]
            request_id = data[2]

            if not isinstance(voices, tuple):
                raise TypeError("Voices must be a tuple")

            if len(voices) > 255:
                raise ValueError("Too many voices")

            msg = struct.pack("<BB", Code.READ_VOICE, len(voices))

            for voice in voices:
                if not isinstance(voice, str):
                    raise TypeError("Each voice must be string")

                voice_bytes = voice.encode("utf-8")

                if len(voice_bytes) > 255:
                    raise ValueError("Voice is too long")

                msg += struct.pack("<B", len(voice_bytes)) + voice_bytes

            msg += struct.pack("<B", request_id)

        case _:
            raise ValueError(f"Not recognized message: {Msg_code}")

    return buildFrame(msg)

# ------------------- DECODE REQUESTS------------------
# --------------- quita los delimitadores -------------
def parseFrame (frame: bytes) -> bytes:
    if not frame.startswith(Start_byte) or not frame.endswith(End_byte):
        return ValueError("Invalid frame, no < > that delimits message")
    return frame[1:-1]

#----------------- decode ---------------------
def decodeRequest(frame: bytes) -> tuple:
    payload = parseFrame(frame)

    if len(payload) == 0:
        raise ValueError("Empty payload")

    MsgCode = payload[0]

    match MsgCode:
        case Code.MOVE_JOINT:
            op_code, part_id, joint_id, target, request_id = struct.unpack("<BBBfB", payload)
            return ("MOVE_JOINT", part_id, joint_id, target, request_id)

        case Code.HOME_JOINT:
            op_code, part_id, joint_id, request_id = struct.unpack("<BBBB", payload)
            return ("HOME_JOINT", part_id, joint_id, request_id)

        case Code.HOME_PART:
            op_code, part_id, request_id = struct.unpack("<BBB", payload)
            return ("HOME_PART", part_id, request_id)

        case Code.HOME_ROBOT:
            op_code, request_id = struct.unpack("<BB", payload)
            return ("HOME_ROBOT", request_id)

        case Code.IDLE_JOINT:
            op_code, part_id, joint_id, request_id = struct.unpack("<BBBB", payload)
            return ("IDLE_JOINT", part_id, joint_id, request_id)

        case Code.IDLE_PART:
            op_code, part_id, request_id = struct.unpack("<BBB", payload)
            return ("IDLE_PART", part_id, request_id)

        case Code.IDLE_ROBOT:
            op_code, request_id = struct.unpack("<BB", payload)
            return ("IDLE_ROBOT", request_id)

        case Code.STOP_PART:
            op_code, part_id, request_id = struct.unpack("<BBB", payload)
            return ("STOP_PART", part_id, request_id)

        case Code.STOP_ROBOT:
            op_code, request_id = struct.unpack("<BB", payload)
            return ("STOP_ROBOT", request_id)

        case Code.GET_JOINT_NAME:
            op_code, part_id, joint_id, request_id = struct.unpack("<BBBB", payload)
            return ("GET_JOINT_NAME", part_id, joint_id, request_id)

        case Code.SET_MODE:
            op_code, part_id, joint_id, mode, request_id = struct.unpack("<BBBBB", payload)
            return ("SET_MODE", part_id, joint_id, mode, request_id)

        case Code.GET_JOINT_FAULT:
            op_code, part_id, joint_id, request_id = struct.unpack("<BBBB", payload)
            return ("GET_JOINT_FAULT", part_id, joint_id, request_id)

        case Code.GET_JOINT_LIMITS:
            op_code, part_id, joint_id, request_id = struct.unpack("<BBBB", payload)
            return ("GET_JOINT_LIMITS", part_id, joint_id, request_id)

        case Code.SET_LANGUAGE:
            op_code, lang_len = struct.unpack("<BB", payload[:2])
            language = payload[2:2 + lang_len].decode("utf-8")
            request_id = struct.unpack("<B", payload[2 + lang_len:3 + lang_len])[0]
            return ("SET_LANGUAGE", language, request_id)

        case Code.SYNTHESIZE:
            op_code, text_len = struct.unpack("<BB", payload[:2])
            text = payload[2:2 + text_len].decode("utf-8")
            request_id = struct.unpack("<B", payload[2 + text_len:3 + text_len])[0]
            return ("SYNTHESIZE", text, request_id)

        case Code.GET_LANGUAGE:
            op_code, request_id = struct.unpack("<BB", payload)
            return ("GET_LANGUAGE", request_id)

        case Code.GET_VOICE:
            op_code, request_id = struct.unpack("<BB", payload)
            return ("GET_VOICE", request_id)

        case Code.SET_VOICE:
            op_code, voice_len = struct.unpack("<BB", payload[:2])
            voice = payload[2:2 + voice_len].decode("utf-8")
            request_id = struct.unpack("<B", payload[2 + voice_len:3 + voice_len])[0]
            return ("SET_VOICE", voice, request_id)

        case _:
            raise ValueError(f"Op code de request no reconocido: {MsgCode:#04x}")
