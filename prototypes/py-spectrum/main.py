import sys, json, queue, threading, time
import numpy as np
import sounddevice as sd
from PySide6 import QtCore, QtWidgets
import pyqtgraph as pg

SAMPLE_RATE = 48000
BLOCKSIZE = 1024
FFT_SIZE = 2048

class OverlayPanel(QtWidgets.QFrame):
    def __init__(self, cheat_path):
        super().__init__()
        self.setFrameShape(QtWidgets.QFrame.StyledPanel)
        self.setStyleSheet("background-color: rgba(255,255,255,0.06); color: white;")
        layout = QtWidgets.QVBoxLayout(self)
        title = QtWidgets.QLabel("UX Guide")
        title.setStyleSheet("font-weight: 600; font-size: 16px;")
        layout.addWidget(title)

        try:
            data = json.load(open(cheat_path, "r", encoding="utf-8"))
        except Exception as e:
            data = {"error": str(e)}

        text = QtWidgets.QTextEdit()
        text.setReadOnly(True)
        text.setStyleSheet("background: transparent;")
        text.setText(json.dumps(data, indent=2))
        layout.addWidget(text)

class SpectrumWidget(pg.PlotWidget):
    def __init__(self):
        super().__init__(background=None)
        self.setYRange(-120, 0)
        self.setLabel('left', 'Level', units='dBFS')
        self.setLabel('bottom', 'Frequency', units='Hz')
        self.showGrid(x=True, y=True)
        self.curve = self.plot(pen=pg.mkPen(width=2))
        self.xs = np.fft.rfftfreq(FFT_SIZE, 1.0 / SAMPLE_RATE)

    def update_spectrum(self, mag_db):
        self.curve.setData(self.xs, mag_db)

class MainWindow(QtWidgets.QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Vocal Stabilizer — Prototype")
        self.resize(900, 520)

        central = QtWidgets.QWidget()
        self.setCentralWidget(central)
        layout = QtWidgets.QHBoxLayout(central)

        self.spectrum = SpectrumWidget()
        layout.addWidget(self.spectrum, 1)

        side = QtWidgets.QVBoxLayout()
        layout.addLayout(side, 0)

        self.modeBox = QtWidgets.QComboBox()
        self.modeBox.addItems(["Beginner", "Pro"])
        side.addWidget(self.modeBox)

        self.overlayBtn = QtWidgets.QPushButton("?")
        self.overlayBtn.setCheckable(True)
        side.addWidget(self.overlayBtn)

        self.overlay = OverlayPanel(cheat_path="../../plugin/resources/cheatsheet.json")
        self.overlay.setVisible(False)
        side.addWidget(self.overlay, 1)

        self.overlayBtn.toggled.connect(self.overlay.setVisible)

        # Audio stream
        self.q = queue.Queue()
        self.stream = sd.InputStream(channels=1, callback=self.on_audio, samplerate=SAMPLE_RATE, blocksize=BLOCKSIZE)
        self.stream.start()

        # Timer for UI updates
        self.timer = QtCore.QTimer(self)
        self.timer.timeout.connect(self.on_tick)
        self.timer.start(16)  # ~60 fps

        self.win = np.blackman(FFT_SIZE)

    def on_audio(self, indata, frames, time_info, status):
        if status:
            print("Audio status:", status, file=sys.stderr)
        # Accumulate blocks into FFT_SIZE
        samples = indata[:,0].copy()
        self.q.put(samples)

    def on_tick(self):
        # Build a frame of FFT_SIZE
        buf = np.zeros(FFT_SIZE, dtype=np.float32)
        filled = 0
        try:
            while filled < FFT_SIZE:
                block = self.q.get_nowait()
                n = min(len(block), FFT_SIZE - filled)
                buf[filled:filled+n] = block[:n]
                filled += n
        except queue.Empty:
            pass

        if filled > 0:
            x = buf * self.win
            spec = np.fft.rfft(x)
            mag = np.abs(spec) + 1e-9
            mag_db = 20*np.log10(mag)
            self.spectrum.update_spectrum(mag_db)

    def closeEvent(self, e):
        try:
            self.stream.stop()
            self.stream.close()
        except Exception:
            pass
        return super().closeEvent(e)

if __name__ == "__main__":
    app = QtWidgets.QApplication(sys.argv)
    w = MainWindow()
    w.show()
    sys.exit(app.exec())
