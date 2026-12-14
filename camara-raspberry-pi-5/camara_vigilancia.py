#!/usr/bin/env python3
"""Cámara de vigilancia con IA: Raspberry Pi 5 y cámara de 5 MP.

Graba solo cuando hay movimiento y le manda una foto al puente de IA (carpeta puente-ia del repositorio),
que le pregunta a Claude o a ChatGPT qué hay en la imagen y te avisa al celular con la foto si es una persona.

A3 Electronics: https://a3electronics-54165.web.app/proyectos/camara-raspberry-pi-5
Requisitos (Raspberry Pi OS Bookworm): sudo apt install -y python3-picamera2 python3-numpy ffmpeg
Uso: A3_TOKEN=tu-token python3 camara_vigilancia.py   (los videos quedan en ~/videos)
El puente puede correr en la misma Raspberry Pi: PUENTE=http://127.0.0.1:8000/evento (valor por defecto).
"""
import base64
import io
import json
import os
import threading
import time
import urllib.request
from datetime import datetime
from pathlib import Path

import numpy as np
from picamera2 import Picamera2
from picamera2.encoders import H264Encoder
from picamera2.outputs import FfmpegOutput

UMBRAL = 7            # diferencia media entre cuadros que cuenta como movimiento; súbelo si graba de más
SEGUIR_GRABANDO = 10  # segundos que sigue grabando después del último movimiento
PUENTE = os.getenv("PUENTE", "http://127.0.0.1:8000/evento")
TOKEN = os.environ["A3_TOKEN"]
CARPETA = Path.home() / "videos"
CARPETA.mkdir(exist_ok=True)


def preguntar_ia(foto_jpg: bytes) -> None:
    """Corre en otro hilo: la grabación no espera a la IA."""
    cuerpo = json.dumps({
        "proyecto": "camara-vigilancia",
        "lecturas": {"hora": datetime.now().strftime("%H:%M")},
        "foto": base64.b64encode(foto_jpg).decode(),
    }).encode()
    req = urllib.request.Request(PUENTE, cuerpo, {"Content-Type": "application/json", "X-Token": TOKEN})
    try:
        with urllib.request.urlopen(req, timeout=60) as r:
            print("IA:", json.load(r))
    except OSError as e:
        print("Puente IA no disponible:", e)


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
                    foto = io.BytesIO()
                    cam.capture_file(foto, format="jpeg")  # una foto por evento para la IA
                    threading.Thread(target=preguntar_ia, args=(foto.getvalue(),), daemon=True).start()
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
