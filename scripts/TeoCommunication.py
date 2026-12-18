import serial
import threading
import time
import logging
import argparse
import yarp

from FinalProtocol import decodeRequest, encodeResponse

# ----------- LOGGING PARA LA TERMINAL (dia hora [tipo de info] Mensaje) ----------------
logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s [%(levelname)s] %(message)s"
)
log = logging.getLogger(__name__)

#---------------- CONFIGURACION ----------------------
BAUDRATE = 115200
STREAM_INTERVAL_S = 0.5 #tiempo de envio de stream (cada 0.5s)

#part_id -> puerto YARP (nombres internos para gazebo/TEO)
PART_PORTS = {
    0: "/teoSim/head",
    1: "/teoSim/trunk",
    2: "/teoSim/leftArm",
    3: "/teoSim/rightArm",
    4: "/teoSim/leftLeg",
    5: "/teoSim/rightLeg",
}

#nombre para el controlBoard_nwc_yarp en YARP
LOCAL_PREFIX = "/teo_bridge"

# modos de los joints desde MBED hacia YARP
MBED_TO_YARP_MODE = {
    0: yarp.VOCAB_CM_FORCE_IDLE,
    1: yarp.VOCAB_CM_POSITION,
}
# modos de los joints desde YARP hacia MBED
YARP_TO_MBED_MODE = {
    yarp.VOCAB_CM_FORCE_IDLE: 0,
    yarp.VOCAB_CM_POSITION: 1,
    yarp.VOCAB_CM_POSITION_DIRECT: 2,
    yarp.VOCAB_CM_VELOCITY: 4,
    yarp.VOCAB_CM_TORQUE: 5,
    yarp.VOCAB_CM_PWM: 6,
    yarp.VOCAB_CM_CURRENT: 7,
    yarp.VOCAB_CM_HW_FAULT: 8,
}

# nombres de los joints
JOINT_NAMES = {
    0: ["Joint 0 (Frontal Neck)", "Joint 1 (Axial Neck)"],
    1: ["Joint 0 (Axial Trunk)", "Joint 1 (Frontal Trunk)"],
    2: ["Joint 0 (Frontal Left Shoulder)", "Joint 1 (Sagittal Left Shoulder)", "Joint 2 (Axial Left Shoulder)", "Joint 3 (Frontal Left Elbow)", "Joint 4 (Axial Left Forearm)", "Joint 5 (Frontal Left Wrist)"],
    3: ["Joint 0 (Frontal Right Shoulder)", "Joint 1 (Sagittal Right Shoulder)", "Joint 2 (Axial Right Shoulder)", "Joint 3 (Frontal Right Elbow)", "Joint 4 (Axial Right Forearm)", "Joint 5 (Frontal Right Wrist)"],
    4: ["Joint 0 (Frontal Left Hip)", "Joint 1 (Sagittal Left Hip)", "Joint 2 (Axial Left Hip)", "Joint 3 (Frontal Left Knee)", "Joint 4 (Frontal Left Ankle)", "Joint 5 (Sagittal Left Ankle)"],
    5: ["Joint 0 (Frontal Right Hip)", "Joint 1 (Sagittal Right Hip)", "Joint 2 (Axial Right Hip)", "Joint 3 (Frontal Right Knee)", "Joint 4 (Frontal Right Ankle)", "Joint 5 (Sagittal Right Ankle)"],
}

Start_byte = b"<"
End_byte   = b">"

#------------------- PART DRIVER --------------------------
class PartDriver:

    def __init__(self, part_id: int, remote_port: str, local_prefix: str):
        self.part_id  = part_id
        self.n_joints = 0  #numero de joints de esa parte (leidos de YARP)

        # Interfaces de YARP
        self._driver = None #conexion del driver
        self._pos = None # mover posicion
        self._vel = None # mover velocidad
        self._enc = None # lee encoders
        self._mode = None # cambia y lee modos
        self._lim = None # lee limites de joints

        # configurar y abrir YARP
        options = yarp.Property()
        options.put("device", "controlBoard_nwc_yarp")
        options.put("remote", remote_port)
        options.put("local",  f"{local_prefix}/part{part_id}")

        driver = yarp.PolyDriver(options)
        if not driver.isValid():
            log.error("Cannot connect to %s", remote_port)
            return

        #guardar el driver
        self._driver = driver

        #obtiene cada intefaz
        self._pos = driver.viewIPositionControl() #interfaz de posicion
        self._vel = driver.viewIVelocityControl() #interfaz de velocidad
        self._enc = driver.viewIEncoders() #interfaz de encoders
        self._mode = driver.viewIControlMode() #interfaz de modos
        self._lim = driver.viewIControlLimits() #interfaz de limites

        # leer numero de joints de esa parte
        if self._enc:
            self.n_joints = self._enc.getAxes()

        log.info("Connected to %s (%d joints)", remote_port, self.n_joints)

    @property
    def ok(self) -> bool:
        return self._driver is not None and self._driver.isValid()

    def close(self):
        if self._driver:
            self._driver.close()

    # ---------------- COMANDOS -----------------------

    def MoveJoint(self, joint_id: int, target: float) -> bool:
        if not self.ok or not self._pos:
            return False

        try:
            self._pos.positionMove(joint_id, target)
            return True

        except Exception as e:
            log.error("MoveJoint error: %s", e)
            return False

    def HomeJoint(self, joint_id: int) -> bool:
        if not self.ok or not self._pos:
            return False

        try:
            self._pos.positionMove(joint_id, 0.0)
            return True
        except Exception as e:
            log.error("HomeJoint error: %s", e)
            return False

    def HomePart(self) -> bool:
        if not self.ok or not self._pos:
            return False

        try:
            targets = yarp.DVector(self.n_joints)
            for i in range(self.n_joints):
                targets[i]= 0.0
            self._pos.positionMove(targets)
            return True
        except Exception as e:
            log.error("HomePart error: %s", e)
            return False

    def IdleJoint(self, joint_id: int) -> bool:
        if not self.ok or not self._mode:
            return False

        try:
            self._mode.setControlMode(joint_id, yarp.VOCAB_CM_FORCE_IDLE)
            return True
        except Exception as e:
            log.error("IdleJoint error: %s", e)
            return False

    def IdlePart(self) -> bool:
        if not self.ok or not self._mode:
            return False

        try:
            modes=yarp.IVector(self.n_joints)
            for i in range(self.n_joints):
                modes[i]= yarp.VOCAB_CM_FORCE_IDLE
            self._mode.setControlModes(modes)
            return True
        except Exception as e:
            log.error("IdlePart error: %s", e)
            return False

    def StopPart(self) -> bool:
        if not self.ok or not self._vel:
            return False

        try:
            joints = yarp.IVector(self.n_joints)
            for i in range(self.n_joints):
                joints[i]= i
            self._pos.stop(self.n_joints, joints)
            return True
        except Exception as e:
            log.error("StopPart error: %s", e)
            return False

    def SetMode(self, joint_id: int, mode_byte: int) -> bool:
        if not self.ok or not self._mode:
            return False

        vocab = MBED_TO_YARP_MODE.get(mode_byte)

        if vocab is None:
            log.warning("Mode %d has no YARP equivalent", mode_byte)
            return False

        try:
            self._mode.setControlMode(joint_id, vocab)
            return True
        except Exception as e:
            log.error("SetMode error: %s", e)
            return False

    # ------------- READ DATA -----------------------

    def ReadEncoders(self) -> list[float] | None:
        if not self.ok or not self._enc:
            return None

        try:
            coords = yarp.DVector(self.n_joints) #vector vacio de floats
            self._enc.getEncoders(coords)
            return [coords[i] for i in range(self.n_joints)]
        except Exception as e:
            log.error("ReadEncoders error: %s", e)
            return None

    def ReadModes(self) -> list[int] | None:
        if not self.ok or not self._mode:
            return None

        try:
            modes_out = yarp.IVector(self.n_joints)
            self._mode.getControlModes(modes_out)
            result = []
            for i in range(self.n_joints):
                mbed_byte = YARP_TO_MBED_MODE.get(modes_out[i], 9)  # 9=STANDBY si desconocido
                result.append(mbed_byte)
            return result
        except Exception as e:
            log.error("ReadModes error: %s", e)
            return None

    def ReadMotionMask(self) -> int | None:

        if not self.ok or not self._pos:
            return None

        try:
            mask = 0
            result = yarp.BVector(1)
            for i in range(self.n_joints):
                if self._pos.checkMotionDone(i, result) and result[0]:
                    mask |= (1 << i)
            return mask
        except Exception as e:
            log.error("ReadMotionMask error: %s", e)
            return None

    def ReadLimits(self, joint_id: int) -> tuple[float, float] | None:
        if not self.ok or not self._lim:
            return None

        try:
            lmin = yarp.DVector(1)
            lmax = yarp.DVector(1)
            self._lim.getLimits(joint_id, lmin, lmax)
            return (lmin[0], lmax[0])
        except Exception as e:
            log.error("get_limits error: %s", e)
            return None

#--------------- COMUNICACION CON TEO -------------------
# HILO 1 (lector): escucha comandos de la MBED y los ejecuta en TEO
# HILO 2 (stream): cada 0.5s lee el estado del robot y lo manda a la MBED

class TeoBridge:
    def __init__(self, puerto_serie: str, baudrate: int):
        # Abrir el puerto serie con la MBED
        self._ser = serial.Serial(puerto_serie, baudrate, timeout= 0.1)
        self._activo = True

        #conectarse a la red YARP
        yarp.Network.init()
        if not yarp.Network.checkNetwork():
            raise RuntimeError("YARP Network not available")

        # Driver por cada parte del robot
        self._parts: dict[int, PartDriver] = {}

        for part_id, remote_port in PART_PORTS.items():
            driver= PartDriver (part_id, remote_port, LOCAL_PREFIX)

            if driver.ok:
                self._parts[part_id]=driver
            else:
                log.warning("Could not connect to part %d (%s)", part_id, remote_port)


        # ---------- HILO 1: LECTOR -------------------------
        self._reader_thread = threading.Thread(target=self._read_loop, daemon=True, name="serial_reader")
        self._reader_thread.start()

        #----------- HILO 2: STREAM -----------------------
        self._stream_thread = threading.Thread(target=self._stream_loop, daemon=True, name="streamer")
        self._stream_thread.start()

        log.info("TeoBridge started on %s", puerto_serie)

    def close(self):
        self._activo = False
        self._reader_thread.join(timeout=2.0)
        self._stream_thread.join(timeout=2.0)

        if self._ser.is_open:
            self._ser.close()

        for driver in self._parts.values():
            driver.close()

        yarp.Network.fini()
        log.info("TeoBridge closed")

    # ---------------------- HILO 1: LECTOR -------------------------
    def _read_loop(self):

        buffer = b""
        while self._activo:
            try:
                data= self._ser.read(self._ser.in_waiting or 1)
                if data:
                    buffer += data
                    messages, buffer = self.ExtractMessages(buffer)

                    for frame in messages:
                        self.ProcessFrame(frame)
            except serial.SerialException as e:
                log.error("Serial error: %s", e)
                break

            time.sleep(0.005)

    @staticmethod
    def ExtractMessages(buffer: bytes) -> tuple[list[bytes], bytes]:
        messages = []
        while True:
            start = buffer.find(Start_byte)

            if start == -1:
                buffer = b""
                break

            end = buffer.find(End_byte, start)

            if end == -1:
                buffer = buffer[start:]
                break

            messages.append(buffer[start:end + 1])
            buffer = buffer[end + 1:]

        return messages, buffer

    def ProcessFrame(self, frame: bytes):
        try:
            decoded= decodeRequest(frame)
            code= decoded[0]
            log.info("[MBED->PC] %s", decoded)

            match code:
                case "MOVE_JOINT":
                    _, part_id, joint_id, target, request_id = decoded

                    driver= self._parts.get(part_id)

                    if driver and driver.MoveJoint(joint_id, target):
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "HOME_JOINT":
                    _, part_id, joint_id, request_id = decoded

                    driver = self._parts.get(part_id)

                    if driver and driver.HomeJoint(joint_id):
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "HOME_PART":
                    _, part_id, request_id = decoded

                    driver = self._parts.get(part_id)

                    if driver and driver.HomePart():
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "HOME_ROBOT":
                    _, request_id= decoded

                    ok = True
                    for part in self._parts.values():
                        if not part.HomePart():
                            ok = False

                    if ok:
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "IDLE_JOINT":
                    _, part_id, joint_id, request_id = decoded

                    driver = self._parts.get(part_id)

                    if driver and driver.IdleJoint(joint_id):
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "IDLE_PART":
                    _, part_id, request_id = decoded

                    driver = self._parts.get(part_id)

                    if driver and driver.IdlePart():
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "IDLE_ROBOT":
                    _, request_id = decoded

                    ok = True
                    for part in self._parts.values():
                        if not part.IdlePart():
                            ok = False

                    if ok:
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "STOP_PART":
                    _, part_id, request_id = decoded

                    driver = self._parts.get(part_id)

                    if driver and driver.StopPart():
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "STOP_ROBOT":
                    _, request_id = decoded

                    ok = True
                    for part in self._parts.values():
                        if not part.StopPart():
                            ok = False

                    if ok:
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "GET_JOINT_NAME":
                    _, part_id, joint_id, request_id = decoded

                    names = JOINT_NAMES.get(part_id, [])
                    if joint_id < len(names):
                        name = names[joint_id]
                    else:
                        name = f"Joint{joint_id}"

                    self.SendResponse(("READ_JOINT_NAME", joint_id, name, request_id))

                case "GET_JOINT_LIMITS":
                    _, part_id, joint_id, request_id = decoded

                    driver = self._parts.get(part_id)
                    if driver:
                        limits =driver.ReadLimits(joint_id)
                    else:
                        limits = None

                    if limits:
                        self.SendResponse(("READ_JOINT_LIMITS", limits[0], limits[1], request_id))
                    else:
                        self.SendResponse(("READ_JOINT_LIMITS", -180.0, 180.0, request_id))

                case "SET_MODE":
                    _, part_id, joint_id, mode, request_id = decoded

                    driver = self._parts.get(part_id)

                    if driver and driver.SetMode(joint_id, mode):
                        self.SendAck(0, request_id)
                    else:
                        self.SendAck(1, request_id)

                case "GET_JOINT_FAULT":
                    _, part_id, joint_id, request_id = decoded
                    self.SendResponse(("READ_JOINT_FAULT", 0, request_id))

                case _:
                    log.warning("Unhandled command: %s", code)

        except Exception as e:
            log.error("Error processing frame %s: %s", frame.hex(), e)

    #-------------------- HILO 2 ---------------------------------
    def _stream_loop (self):
        while self._activo:
            for part_id, driver in self._parts.items():

                encoders = driver.ReadEncoders()
                if encoders:
                    self.SendResponse(("READ_ENCODERS", part_id, encoders))

                modes = driver.ReadModes()
                if modes:
                    self.SendResponse(("READ_MODES", part_id, modes))

                mask = driver.ReadMotionMask()
                if mask is not None:
                    self.SendResponse(("CHECK_MOTION", part_id, mask))

            time.sleep(STREAM_INTERVAL_S)

    #---------------- RESPONSES PC----------------
    def SendResponse(self, data: tuple) -> bool:
        try:
            frame = encodeResponse(data)
            self._ser.write(frame)
            log.info("[out] %.3f %s", time.time(), data)
            return True

        except Exception as e:
            log.error("Error sending response %s: %s", data[0], e)
            return False

    def SendAck(self, error_code: int, request_id: int) -> bool:
        try:
            frame = encodeResponse(("ACK", error_code, request_id))
            self._ser.write(frame)
            log.info("[out] %.3f ACK error= %d req_id= %d", time.time(), error_code, request_id)
            return True
        except Exception as e:
            log.error("Error sending ACK: %s", e)
            return False

if __name__ == "__main__":

    parser = argparse.ArgumentParser(description="TEO Bridge: MBED <-> YARP")
    parser.add_argument("--port",     default="COM9", help="Serial port (e.g. COM9 or /dev/ttyACM0)")
    parser.add_argument("--baudrate", type=int, default=BAUDRATE)
    parser.add_argument("--interval", type=float, default=STREAM_INTERVAL_S, help="Stream interval in seconds (default 0.5)")
    args = parser.parse_args()

    STREAM_INTERVAL_S = args.interval

    bridge = TeoBridge(args.port, args.baudrate)

    try:
        while True:
            time.sleep(0.1)
    except KeyboardInterrupt:
        print("\nStopping...")
    finally:
        bridge.close()
