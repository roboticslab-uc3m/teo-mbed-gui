import sys
import time
import logging

from PySide6.QtCore import QObject, Signal, Qt, QTimer
from PySide6.QtGui import QFont, QColor
from PySide6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QPushButton, QComboBox, QLabel, QListWidget, QListWidgetItem,
    QTextEdit, QGroupBox, QSpinBox, QFormLayout, QSplitter
)

import serial.tools.list_ports

from TeoCommunicationGui import TeoManager  # version sin YARP para la GUI
# Esta version usa TeoCommunicationGui.py para no depender de YARP.

class GuiTeoManager(QObject):
    frame_decoded = Signal(tuple)
    raw_received  = Signal(bytes)
    error_signal  = Signal(str)

    def __init__(self, port, baudrate):
        super().__init__()  # solo inicializa el QObject

        # Creamos una subclase "al vuelo" de TeoManager que sobrescribe
        # ProcessFrame para emitir las señales hacia la GUI.
        gui = self
        class _Manager(TeoManager):
            def ProcessFrame(self, frame: bytes) -> None:
                try:
                    from FinalProtocol import decodeRequest
                    decoded = decodeRequest(frame)
                    gui.raw_received.emit(frame)
                    gui.frame_decoded.emit(decoded)
                except Exception as e:
                    gui.error_signal.emit(f"Decode error: {e}  raw={frame.hex()}")

        self._mgr = _Manager(port, baudrate)

    # Reexportamos los métodos que la GUI necesita llamar
    def SendAck(self, error_code: int, request_id: int) -> bool:
        return self._mgr.SendAck(error_code, request_id)

    def SendResponse(self, data: tuple) -> bool:
        return self._mgr.SendResponse(data)

    def close(self):
        self._mgr.close()

# ============================================================
#  Ventana principal
# ============================================================
class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("MBED Test GUI - TFG TEO")
        self.resize(1100, 650)

        self._manager: GuiTeoManager = None
        self._tx_count = 0
        self._rx_count = 0
        self._last_request_id = None

        self._build_ui()
        self._refresh_ports()

    def _build_ui(self):
        central = QWidget()
        self.setCentralWidget(central)
        layout = QVBoxLayout(central)

        # --- Conexión ---
        conn_box = QGroupBox("Conexión")
        conn_layout = QHBoxLayout(conn_box)
        conn_layout.addWidget(QLabel("Puerto:"))
        self.port_combo = QComboBox()
        self.port_combo.setMinimumWidth(220)
        conn_layout.addWidget(self.port_combo)

        self.refresh_btn = QPushButton("Refrescar")
        self.refresh_btn.clicked.connect(self._refresh_ports)
        conn_layout.addWidget(self.refresh_btn)

        self.connect_btn = QPushButton("Conectar")
        self.connect_btn.clicked.connect(self._toggle_connection)
        conn_layout.addWidget(self.connect_btn)

        self.status_label = QLabel("Desconectado")
        self.status_label.setStyleSheet("color: gray; font-weight: bold;")
        conn_layout.addWidget(self.status_label)

        conn_layout.addStretch()
        self.stats_label = QLabel("RX: 0 | TX: 0")
        conn_layout.addWidget(self.stats_label)

        layout.addWidget(conn_box)

        # --- Splitter ---
        splitter = QSplitter(Qt.Horizontal)

        # Panel izquierdo
        left = QWidget()
        left_layout = QVBoxLayout(left)
        left_layout.addWidget(QLabel("<b>Mensajes recibidos de la MBED:</b>"))
        self.msg_list = QListWidget()
        self.msg_list.setFont(QFont("Consolas", 10))
        self.msg_list.itemClicked.connect(self._on_msg_clicked)
        left_layout.addWidget(self.msg_list)

        clear_btn = QPushButton("Limpiar lista")
        clear_btn.clicked.connect(self.msg_list.clear)
        left_layout.addWidget(clear_btn)
        splitter.addWidget(left)

        # Panel derecho
        right = QWidget()
        right_layout = QVBoxLayout(right)

        send_box = QGroupBox("Enviar ACK a la MBED")
        send_form = QFormLayout(send_box)

        self.req_id_spin = QSpinBox()
        self.req_id_spin.setRange(0, 255)
        send_form.addRow("request_id:", self.req_id_spin)

        send_buttons_row = QHBoxLayout()
        self.btn_ack_ok = QPushButton("✓ ACK OK")
        self.btn_ack_ok.setStyleSheet("background-color: #c8f7c5; padding: 6px;")
        self.btn_ack_ok.clicked.connect(lambda: self._send_ack(0))
        send_buttons_row.addWidget(self.btn_ack_ok)

        self.btn_ack_err = QPushButton("✗ ACK ERROR")
        self.btn_ack_err.setStyleSheet("background-color: #f7c5c5; padding: 6px;")
        self.btn_ack_err.clicked.connect(lambda: self._send_ack(1))
        send_buttons_row.addWidget(self.btn_ack_err)

        send_form.addRow(send_buttons_row)

        self.hint_label = QLabel(
            "<i>Pulsa un mensaje recibido para auto-rellenar el request_id.</i>"
        )
        self.hint_label.setStyleSheet("color: gray;")
        send_form.addRow(self.hint_label)

        right_layout.addWidget(send_box)

        log_box = QGroupBox("Log raw (hex)")
        log_layout = QVBoxLayout(log_box)
        self.raw_log = QTextEdit()
        self.raw_log.setReadOnly(True)
        self.raw_log.setFont(QFont("Consolas", 9))
        log_layout.addWidget(self.raw_log)

        clear_log_btn = QPushButton("Limpiar log")
        clear_log_btn.clicked.connect(self.raw_log.clear)
        log_layout.addWidget(clear_log_btn)
        right_layout.addWidget(log_box, 1)

        splitter.addWidget(right)
        splitter.setSizes([600, 500])
        layout.addWidget(splitter, 1)

    # ---------- conexión ----------
    def _refresh_ports(self):
        self.port_combo.clear()
        for p in serial.tools.list_ports.comports():
            self.port_combo.addItem(f"{p.device} - {p.description}", p.device)
        if self.port_combo.count() == 0:
            self.port_combo.addItem("(no hay puertos)", None)

    def _toggle_connection(self):
        if self._manager is not None:
            self._disconnect()
        else:
            self._connect()

    def _connect(self):
        port = self.port_combo.currentData()
        if not port:
            self._log("⚠ No hay puerto seleccionado", "orange")
            return
        try:
            self._manager = GuiTeoManager(port, 115200)
            self._manager.frame_decoded.connect(self.on_frame_decoded)
            self._manager.raw_received.connect(self.on_raw)
            self._manager.error_signal.connect(self.on_error)
            self.connect_btn.setText("Desconectar")
            self.status_label.setText(f"Conectado a {port}")
            self.status_label.setStyleSheet("color: green; font-weight: bold;")
            self._log(f"✓ Conectado a {port} @ 115200 baud", "green")
        except Exception as e:
            self._log(f"⚠ Error al conectar: {e}", "red")
            self._manager = None

    def _disconnect(self):
        if self._manager:
            try:
                self._manager.close()
            except Exception:
                pass
            self._manager = None
        self.connect_btn.setText("Conectar")
        self.status_label.setText("Desconectado")
        self.status_label.setStyleSheet("color: gray; font-weight: bold;")
        self._log("Desconectado", "gray")

    # ---------- recepción ----------
    def on_frame_decoded(self, decoded: tuple):
        self._rx_count += 1
        self._update_stats()

        # Construir texto legible
        parts = [str(x) for x in decoded]
        text = f"[{time.strftime('%H:%M:%S')}] " + "  ".join(parts)
        item = QListWidgetItem(text)

        # El último elemento de la tupla suele ser el request_id
        # excepto en READ_ENCODERS y READ_MODES que no lo llevan
        request_id = None
        if decoded[0] in ("HOME_ROBOT", "IDLE_ROBOT", "STOP_ROBOT"):
            request_id = decoded[1]
        elif decoded[0] in ("HOME_PART", "IDLE_PART", "STOP_PART", "SET_LANGUAGE", "SYNTHESIZE"):
            request_id = decoded[2]
        elif decoded[0] in ("HOME_JOINT", "IDLE_JOINT", "GET_JOINT_NAME",
                            "GET_JOINT_FAULT", "GET_JOINT_LIMITS"):
            request_id = decoded[3]
        elif decoded[0] in ("MOVE_JOINT", "SET_MODE"):
            request_id = decoded[4]

        if request_id is not None:
            item.setData(Qt.UserRole, request_id)
            self._last_request_id = request_id
            self.req_id_spin.setValue(request_id)

        self.msg_list.addItem(item)
        self.msg_list.scrollToBottom()

    def on_raw(self, data: bytes):
        hex_str = " ".join(f"{b:02X}" for b in data)
        self._log(f"RX: {hex_str}", "#0066aa")

    def on_error(self, msg: str):
        self._log(f"⚠ {msg}", "red")

    # ---------- envío ----------
    def _send_ack(self, error_code: int):
        if self._manager is None:
            self._log("⚠ No conectado", "orange")
            return
        rid = self.req_id_spin.value()
        ok = self._manager.SendAck(error_code, rid)
        if ok:
            self._tx_count += 1
            self._update_stats()
            label = "OK" if error_code == 0 else f"ERR({error_code})"
            self._log(f"TX: ACK {label} request_id={rid}", "#aa6600")

    def _on_msg_clicked(self, item: QListWidgetItem):
        rid = item.data(Qt.UserRole)
        if rid is not None:
            self.req_id_spin.setValue(rid)

    # ---------- helpers ----------
    def _log(self, text: str, color: str = "black"):
        self.raw_log.append(f'<span style="color:{color};">{text}</span>')

    def _update_stats(self):
        self.stats_label.setText(f"RX: {self._rx_count} | TX: {self._tx_count}")

    def closeEvent(self, e):
        self._disconnect()
        super().closeEvent(e)


def main():
    app = QApplication(sys.argv)
    w = MainWindow()
    w.show()
    sys.exit(app.exec())


if __name__ == "__main__":
    main()
