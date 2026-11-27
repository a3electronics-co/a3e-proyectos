#!/usr/bin/env python3
"""Cámara de vigilancia con Raspberry Pi 5 y cámara de 5 MP: graba solo cuando hay movimiento.

A3 Electronics: https://a3electronics-54165.web.app/proyectos/camara-raspberry-pi-5
Requisitos (Raspberry Pi OS Bookworm): sudo apt install -y python3-picamera2 python3-numpy ffmpeg
Uso: python3 camara_vigilancia.py   (los videos quedan en ~/videos)
"""
import time
from datetime import datetime
from pathlib import Path

import numpy as np
from picamera2 import Picamera2
from picamera2.encoders import H264Encoder
from picamera2.outputs import FfmpegOutput

UMBRAL = 7          # diferencia media entre cuadros que cuenta como movimiento; súbelo si graba de más
SEGUIR_GRABANDO = 10  # segundos que sigue grabando después del último movimiento
CARPETA = Path.home() / "videos"
CARPETA.mkdir(exist_ok=True)

cam = Picamera2()
cam.configure(cam.create_video_configuration(main={"size": (1280, 720)}, lores={"size": (320, 240), "format": "YUV420"}))
encoder = H264Encoder(bitrate=4_000_000)
cam.start()

anterior = None
grabando = False
ultimo_movimiento = 0.0
print("Vigilando... Ctrl+C para salir")
try:
    while True:
        actual = cam.capture_array("lores")[:240, :320].astype(np.int16)
        if anterior is not None:
            diferencia = np.abs(actual - anterior).mean()
            if diferencia > UMBRAL:
                ultimo_movimiento = time.time()
                if not grabando:
                    archivo = CARPETA / f"movimiento-{datetime.now():%Y%m%d-%H%M%S}.mp4"
                    cam.start_encoder(encoder, FfmpegOutput(str(archivo)))
                    grabando = True
                    print("Grabando", archivo)
            elif grabando and time.time() - ultimo_movimiento > SEGUIR_GRABANDO:
                cam.stop_encoder()
                grabando = False
                print("Listo")
        anterior = actual
        time.sleep(0.2)
except KeyboardInterrupt:
    pass
finally:
    if grabando:
        cam.stop_encoder()
    cam.stop()
