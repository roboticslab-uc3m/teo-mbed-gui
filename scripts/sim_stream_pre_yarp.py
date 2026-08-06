"""
sim_stream_pre_yarp.py

Prueba auxiliar anterior a la integración con YARP.
Simula el flujo de datos que el PC enviaría a la placa STM32:
- nombres de articulaciones
- límites articulares
- stream periódico de encoders
- stream periódico de modos

No utiliza YARP ni Gazebo. Solo genera tramas con FinalProtocol.py.
"""

import argparse
import math
import time
from typing import Optional

try:
    import serial
except ImportError:
    serial = None

from FinalProtocol import encodeResponse


BAUDRATE = 115200

# Identificadores de partes usados por la interfaz.
PARTS = {
    0: "head",
    1: "trunk",
    2: "leftArm",
    3: "rightArm",
    4: "leftLeg",
    5: "rightLeg",
}

JOINT_NAMES = {
    0: [
        "Joint 0 (Frontal Neck)",
        "Joint 1 (Axial Neck)",
    ],
    1: [
        "Joint 0 (Axial Trunk)",
        "Joint 1 (Frontal Trunk)",
    ],
    2: [
        "Joint 0 (Frontal Left Shoulder)",
        "Joint 1 (Sagittal Left Shoulder)",
        "Joint 2 (Axial Left Shoulder)",
        "Joint 3 (Frontal Left Elbow)",
        "Joint 4 (Axial Left Forearm)",
        "Joint 5 (Frontal Left Wrist)",
    ],
    3: [
        "Joint 0 (Frontal Right Shoulder)",
        "Joint 1 (Sagittal Right Shoulder)",
        "Joint 2 (Axial Right Shoulder)",
        "Joint 3 (Frontal Right Elbow)",
        "Joint 4 (Axial Right Forearm)",
        "Joint 5 (Frontal Right Wrist)",
    ],
    4: [
        "Joint 0 (Frontal Left Hip)",
        "Joint 1 (Sagittal Left Hip)",
        "Joint 2 (Axial Left Hip)",
        "Joint 3 (Frontal Left Knee)",
        "Joint 4 (Frontal Left Ankle)",
        "Joint 5 (Sagittal Left Ankle)",
    ],
    5: [
        "Joint 0 (Frontal Right Hip)",
        "Joint 1 (Sagittal Right Hip)",
        "Joint 2 (Axial Right Hip)",
        "Joint 3 (Frontal Right Knee)",
        "Joint 4 (Frontal Right Ankle)",
        "Joint 5 (Sagittal Right Ankle)",
    ],
}

# Valores aproximados para pruebas de pantalla. No proceden del robot real.
JOINT_LIMITS = {
    0: [(-30.0, 30.0), (-45.0, 45.0)],
    1: [(-30.0, 30.0), (-20.0, 20.0)],
    2: [(-90.0, 90.0), (-45.0, 120.0), (-90.0, 90.0), (-90.0, 0.0), (-90.0, 90.0), (-30.0, 30.0)],
    3: [(-90.0, 90.0), (-45.0, 120.0), (-90.0, 90.0), (-90.0, 0.0), (-90.0, 90.0), (-30.0, 30.0)],
    4: [(-45.0, 45.0), (-90.0, 90.0), (-45.0, 45.0), (0.0, 100.0), (-30.0, 30.0), (-45.0, 45.0)],
    5: [(-45.0, 45.0), (-90.0, 90.0), (-45.0, 45.0), (0.0, 100.0), (-30.0, 30.0), (-45.0, 45.0)],
}

# Bytes de modo usados solo para probar los colores/estados en la pantalla.
MODE_IDLE = 0
MODE_POSITION = 1
MODE_POSITION_DIRECT = 2
MODE_VELOCITY = 4
MODE_STANDBY = 9

MODE_NAMES = {
    MODE_IDLE: "IDLE",
    MODE_POSITION: "POSITION",
    MODE_POSITION_DIRECT: "POSITION_DIRECT",
    MODE_VELOCITY: "VELOCITY",
    MODE_STANDBY: "STANDBY",
}


class Sender:
    def __init__(self, port: Optional[str], baudrate: int, dry_run: bool):
        self.dry_run = dry_run
        self.ser = None

        if not dry_run:
            if serial is None:
                raise RuntimeError("pyserial no está instalado. Ejecuta: pip install pyserial")
            self.ser = serial.Serial(port, baudrate, timeout=0.1)
            time.sleep(1.0)
            print(f"Puerto abierto: {port} @ {baudrate} baudios")
        else:
            print("Modo dry-run: no se abre puerto serie, solo se imprimen tramas.")

    def send(self, data: tuple, delay: float = 0.05):
        frame = encodeResponse(data)

        if self.ser is not None:
            self.ser.write(frame)
            self.ser.flush()

        print(f"TX {data}  HEX: {frame.hex(' ')}")
        time.sleep(delay)

    def close(self):
        if self.ser is not None and self.ser.is_open:
            self.ser.close()
            print("Puerto cerrado")


def send_joint_names_and_limits(sender: Sender, part_id: int, delay: float, request_id: int) -> int:
    """Envía una vez los nombres y límites de las articulaciones de una parte."""
    names = JOINT_NAMES[part_id]
    limits = JOINT_LIMITS[part_id]

    print(f"\nEnviando nombres y límites de {PARTS[part_id]}...\n")

    for joint_id, name in enumerate(names):
        sender.send(("READ_JOINT_NAME", part_id, joint_id, name, request_id), delay)
        request_id = (request_id + 1) % 256

        min_value, max_value = limits[joint_id]
        sender.send(("READ_JOINT_LIMITS", part_id, joint_id, min_value, max_value, request_id), delay)
        request_id = (request_id + 1) % 256

    return request_id


def make_encoder_values(n_joints: int, sample: int) -> list[float]:
    """Genera valores variables para ver cambios en pantalla."""
    encoders = []

    for joint_id in range(n_joints):
        offset = joint_id * 5.0
        amplitude = 8.0 + joint_id
        value = offset + amplitude * math.sin(0.25 * sample + joint_id * 0.5)
        encoders.append(round(value, 2))

    return encoders


def make_mode_values(n_joints: int, sample: int) -> list[int]:
    """Genera modos variables para probar los cambios de color de la pantalla."""
    modes = [MODE_POSITION] * n_joints

    # Se cambia algún modo cada ciertos ciclos para que sea visible en pantalla.
    if sample % 6 == 0:
        modes[0] = MODE_IDLE

    if n_joints > 2 and sample % 8 == 0:
        modes[2] = MODE_VELOCITY

    if n_joints > 4 and sample % 10 == 0:
        modes[4] = MODE_STANDBY

    return modes


def send_stream(sender: Sender, part_id: int, period: float, frame_delay: float, samples: Optional[int]):
    """Envía un stream periódico de encoders y modos."""
    n_joints = len(JOINT_NAMES[part_id])
    sample = 0

    print(f"\nIniciando stream de encoders y modos de {PARTS[part_id]}...\n")

    while samples is None or sample < samples:
        encoders = make_encoder_values(n_joints, sample)
        modes = make_mode_values(n_joints, sample)
        mode_text = [MODE_NAMES.get(m, str(m)) for m in modes]

        sender.send(("READ_ENCODERS", part_id, encoders), frame_delay)
        print(f"   Encoders simulados: {encoders}")

        sender.send(("READ_MODES", part_id, modes), frame_delay)
        print(f"   Modos simulados: {mode_text}\n")

        sample += 1
        time.sleep(period)


def main():
    parser = argparse.ArgumentParser(description="Simulación pre-YARP del stream PC -> STM32")
    parser.add_argument("--port", default="COM9", help="Puerto serie. Ejemplo: COM9")
    parser.add_argument("--baudrate", type=int, default=BAUDRATE)
    parser.add_argument("--part", type=int, default=3, choices=PARTS.keys(), help="Parte del robot a simular")
    parser.add_argument("--period", type=float, default=0.5, help="Pausa entre ciclos del stream")
    parser.add_argument("--frame-delay", type=float, default=0.08, help="Pausa entre tramas consecutivas")
    parser.add_argument("--samples", type=int, default=None, help="Número de ciclos. Si no se indica, es continuo")
    parser.add_argument("--dry-run", action="store_true", help="No abre puerto serie, solo imprime las tramas")
    parser.add_argument("--no-static", action="store_true", help="No envía nombres ni límites, solo stream")
    args = parser.parse_args()

    sender = Sender(args.port, args.baudrate, args.dry_run)

    try:
        request_id = 1

        if not args.no_static:
            request_id = send_joint_names_and_limits(sender, args.part, args.frame_delay, request_id)
            time.sleep(0.5)

        send_stream(sender, args.part, args.period, args.frame_delay, args.samples)

    except KeyboardInterrupt:
        print("\nPrueba detenida por el usuario")
    finally:
        sender.close()


if __name__ == "__main__":
    main()
