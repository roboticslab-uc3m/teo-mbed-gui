"""
TeoCommunicationGui.py

Version minima de comunicacion serie para usar con gui_test.py.
No importa YARP ni se conecta con Gazebo/TEO. Solo abre el puerto serie,
lee tramas delimitadas por '<' y '>', y permite enviar respuestas usando
FinalProtocol.encodeResponse().
"""

import logging
import threading
import time

import serial

from FinalProtocol import decodeRequest, encodeResponse


logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s [%(levelname)s] %(message)s"
)
log = logging.getLogger(__name__)


Start_byte = b"<"
End_byte = b">"


class TeoManager:
    """
    Gestor minimo de comunicacion serie para la GUI de pruebas.

    Esta clase mantiene el mismo nombre que esperaba gui_test.py, pero no
    depende de YARP. La GUI crea una subclase que sobrescribe ProcessFrame()
    para decodificar y mostrar las tramas recibidas.
    """

    def __init__(self, puerto_serie: str, baudrate: int = 115200):
        self._ser = serial.Serial(puerto_serie, baudrate, timeout=0.1)
        self._activo = True
        self._write_lock = threading.Lock()

        self._reader_thread = threading.Thread(
            target=self._read_loop,
            daemon=True,
            name="serial_reader_gui"
        )
        self._reader_thread.start()

        log.info("TeoManager GUI iniciado en %s a %d baudios", puerto_serie, baudrate)

    def close(self):
        self._activo = False

        if hasattr(self, "_reader_thread") and self._reader_thread.is_alive():
            self._reader_thread.join(timeout=1.0)

        if hasattr(self, "_ser") and self._ser.is_open:
            self._ser.close()

        log.info("TeoManager GUI cerrado")

    def _read_loop(self):
        buffer = b""

        while self._activo:
            try:
                data = self._ser.read(self._ser.in_waiting or 1)

                if data:
                    buffer += data
                    frames, buffer = self.ExtractMessages(buffer)

                    for frame in frames:
                        self.ProcessFrame(frame)

            except serial.SerialException as e:
                log.error("Error serie: %s", e)
                break
            except Exception as e:
                log.error("Error leyendo trama: %s", e)

            time.sleep(0.005)

    @staticmethod
    def ExtractMessages(buffer: bytes) -> tuple[list[bytes], bytes]:
        """
        Extrae todas las tramas completas delimitadas por '<' y '>'.
        Devuelve la lista de tramas y el resto del buffer que queda incompleto.
        """
        messages = []

        while True:
            start = buffer.find(Start_byte)

            if start == -1:
                # No hay inicio de trama: se descarta basura del buffer.
                buffer = b""
                break

            end = buffer.find(End_byte, start)

            if end == -1:
                # Hay inicio, pero todavia no ha llegado el final.
                buffer = buffer[start:]
                break

            messages.append(buffer[start:end + 1])
            buffer = buffer[end + 1:]

        return messages, buffer

    def ProcessFrame(self, frame: bytes) -> None:
        """
        Metodo pensado para ser sobrescrito desde gui_test.py.
        Si se usa esta clase directamente, solo decodifica y escribe en log.
        """
        try:
            decoded = decodeRequest(frame)
            log.info("[MBED->PC] %s", decoded)
        except Exception as e:
            log.error("No se pudo decodificar la trama %s: %s", frame.hex(), e)

    def SendResponse(self, data: tuple) -> bool:
        """
        Codifica y envia una respuesta del protocolo hacia la MBED.
        Ejemplo: ('READ_ENCODERS', part_id, [0.0, 1.0])
        """
        try:
            frame = encodeResponse(data)
            with self._write_lock:
                self._ser.write(frame)
                self._ser.flush()
            log.info("[PC->MBED] %s", data)
            return True
        except Exception as e:
            log.error("Error enviando respuesta %s: %s", data, e)
            return False

    def SendAck(self, error_code: int, request_id: int) -> bool:
        """
        Envia un ACK siguiendo el protocolo final.
        error_code = 0 indica OK; otros valores indican error.
        """
        return self.SendResponse(("ACK", error_code, request_id))
