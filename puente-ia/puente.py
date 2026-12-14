"""Puente de IA para los proyectos de A3 Electronics.

Los ESP32 (y la Raspberry Pi) envían sus lecturas aquí. El puente le pide a una IA (Claude, ChatGPT o
DeepSeek) que las interprete, devuelve un mensaje corto para la pantalla del proyecto y, si hay algo
importante, te avisa al celular por Telegram y/o ntfy. Las claves de IA viven solo aquí, nunca en la placa.

Variables de entorno:
  A3_TOKEN            el mismo TOKEN de los .ino (obligatorio)
  LLM                 "claude" (por defecto), "chatgpt" o "deepseek"
  ANTHROPIC_API_KEY   para Claude (o inicia sesión con `ant auth login`)
  OPENAI_API_KEY      para ChatGPT
  DEEPSEEK_API_KEY    para DeepSeek (no analiza fotos: la cámara usa solo el texto)
  CLAUDE_MODEL        por defecto claude-opus-5-5
  OPENAI_MODEL        por defecto gpt-4o-mini
  DEEPSEEK_MODEL      por defecto deepseek-chat
  TELEGRAM_TOKEN y TELEGRAM_CHAT_ID   avisos por Telegram (crea el bot con @BotFather)
  NTFY_TOPIC          avisos con la app ntfy (elige un nombre difícil de adivinar)
  ESPERA_AVISOS       segundos mínimos entre avisos del mismo proyecto (por defecto 300)

Ejecutar:  uvicorn puente:app --host 0.0.0.0 --port 8000
"""
import base64
import json
import os
import time
import unicodedata
from collections import defaultdict, deque

import httpx
from fastapi import FastAPI, Header, HTTPException
from pydantic import BaseModel

TOKEN = os.environ["A3_TOKEN"]
LLM = os.getenv("LLM", "claude")
CLAUDE_MODEL = os.getenv("CLAUDE_MODEL", "claude-opus-5-5")
ESPERA_AVISOS = int(os.getenv("ESPERA_AVISOS", "300"))
# Modelos de Claude con respaldo automático del lado del servidor si el principal se niega a responder.
FALLBACK_MODELS = {"claude-opus-5-5", "claude-opus-5", "claude-sonnet-5-5", "claude-fable-5-2", "claude-fable-5-1"}

# Qué es cada proyecto: la IA interpreta mejor las lecturas sabiendo de dónde vienen.
PROYECTOS = {
    "detector-gases": "Detector de gases en una casa: MQ-2 (gas propano/natural y humo) y MQ-135 (calidad del aire) en % sobre "
                      "la referencia con aire limpio, más temperatura y humedad. Una subida fuerte del MQ-2 puede ser una fuga de gas.",
    "alarma-pir": "Alarma de movimiento con sensor PIR en una casa. 'detecciones' es cuántas veces se activó en los últimos 10 minutos "
                  "y 'armada' si el dueño la dejó activa. Considera la hora del día.",
    "estacion-meteorologica": "Estación meteorológica casera en Colombia: temperatura (°C), humedad (%) y presión (hPa). "
                              "Una caída de presión de varios hPa en pocas horas suele anunciar lluvia.",
    "monitor-plantas": "Monitor de una planta en maceta: humedad del suelo (%), temperatura y humedad del aire.",
    "riego-automatico": "Riego automático: humedad del suelo (%) y si la bomba acaba de regar. Si riega muy seguido puede haber "
                        "una fuga, el tanque vacío o el sensor fuera de la tierra.",
    "camara-vigilancia": "Cámara de vigilancia que detectó movimiento. Describe la foto: si hay una persona, un animal o nada.",
}

SISTEMA = (
    "Eres el asistente de un proyecto de electrónica con sensores. Recibes las lecturas actuales y las anteriores. "
    "Responde SOLO un JSON con: nivel ('normal', 'atencion' o 'peligro'), pantalla (máximo 40 caracteres, para una "
    "pantalla pequeña) y mensaje (máximo 2 frases en español de Colombia para el celular del dueño, con qué hacer). "
    "Usa 'peligro' solo si hay riesgo para personas o bienes. No inventes datos que no estén en las lecturas."
)
ESQUEMA = {
    "type": "object",
    "properties": {
        "nivel": {"type": "string", "enum": ["normal", "atencion", "peligro"]},
        "pantalla": {"type": "string"},
        "mensaje": {"type": "string"},
    },
    "required": ["nivel", "pantalla", "mensaje"],
    "additionalProperties": False,
}

historial: dict[str, deque] = defaultdict(lambda: deque(maxlen=12))  # últimas lecturas por proyecto, en memoria
ultimo_aviso: dict[str, float] = {}
app = FastAPI()


class Evento(BaseModel):
    proyecto: str
    lecturas: dict = {}
    alarma: bool = False   # la placa ya detectó algo grave por su cuenta (umbral local)
    foto: str | None = None  # JPEG en base64, solo la cámara


def para_pantalla(texto: str, largo: int = 40) -> str:
    """Las fuentes de las pantallas OLED no traen tildes ni comillas: deja solo ASCII imprimible."""
    plano = unicodedata.normalize("NFKD", texto).encode("ascii", "ignore").decode()
    return "".join(c for c in plano if 32 <= ord(c) < 127 and c not in '"\\')[:largo]


def debe_avisar(proyecto: str, nivel: str, alarma: bool, ahora: float) -> bool:
    if not alarma and nivel == "normal":
        return False
    return ahora - ultimo_aviso.get(proyecto, -1e9) >= ESPERA_AVISOS


def preguntar_ia(texto: str, foto: str | None) -> dict:
    if LLM == "claude":
        import anthropic
        contenido = [{"type": "text", "text": texto}]
        if foto:
            contenido.insert(0, {"type": "image", "source": {"type": "base64", "media_type": "image/jpeg", "data": foto}})
        extra = {"betas": ["server-side-fallback-2026-07-01"], "fallbacks": "default"} if CLAUDE_MODEL in FALLBACK_MODELS else {}
        r = anthropic.Anthropic().beta.messages.create(
            model=CLAUDE_MODEL, max_tokens=2000, system=SISTEMA, messages=[{"role": "user", "content": contenido}],
            output_config={"effort": "low", "format": {"type": "json_schema", "schema": ESQUEMA}}, **extra,
        )
        if r.stop_reason == "refusal":
            raise RuntimeError("la IA no quiso responder")
        return json.loads(next(b.text for b in r.content if b.type == "text"))

    from openai import OpenAI
    if LLM == "deepseek":
        cliente, modelo = OpenAI(api_key=os.environ["DEEPSEEK_API_KEY"], base_url="https://api.deepseek.com"), os.getenv("DEEPSEEK_MODEL", "deepseek-chat")
        foto = None  # deepseek-chat no recibe imágenes
    else:
        cliente, modelo = OpenAI(), os.getenv("OPENAI_MODEL", "gpt-4o-mini")
    contenido = [{"type": "text", "text": texto}]
    if foto:
        contenido.append({"type": "image_url", "image_url": {"url": f"data:image/jpeg;base64,{foto}"}})
    r = cliente.chat.completions.create(
        model=modelo, response_format={"type": "json_object"},
        messages=[{"role": "system", "content": SISTEMA + " Formato: " + json.dumps(ESQUEMA)}, {"role": "user", "content": contenido}],
    )
    return json.loads(r.choices[0].message.content)


def avisar(titulo: str, mensaje: str, foto: str | None = None) -> None:
    """Envía el aviso a los canales configurados. Un canal que falla no detiene a los demás."""
    tg, chat, topic = os.getenv("TELEGRAM_TOKEN"), os.getenv("TELEGRAM_CHAT_ID"), os.getenv("NTFY_TOPIC")
    if tg and chat:
        try:
            url = f"https://api.telegram.org/bot{tg}"
            if foto:
                httpx.post(f"{url}/sendPhoto", data={"chat_id": chat, "caption": f"{titulo}\n{mensaje}"},
                           files={"photo": ("foto.jpg", base64.b64decode(foto), "image/jpeg")}, timeout=20)
            else:
                httpx.post(f"{url}/sendMessage", data={"chat_id": chat, "text": f"{titulo}\n{mensaje}"}, timeout=20)
        except httpx.HTTPError as e:
            print("Telegram falló:", e)
    if topic:
        try:
            httpx.post(f"https://ntfy.sh/{topic}", content=mensaje.encode(), headers={"Title": para_pantalla(titulo, 80)}, timeout=20)
        except httpx.HTTPError as e:
            print("ntfy falló:", e)


@app.post("/evento")
def evento(e: Evento, x_token: str | None = Header(None)):
    if x_token != TOKEN:
        raise HTTPException(status_code=401)
    ahora = time.time()
    anteriores = list(historial[e.proyecto])
    historial[e.proyecto].append({"hora": time.strftime("%H:%M"), **e.lecturas})
    texto = (
        f"Proyecto: {PROYECTOS.get(e.proyecto, e.proyecto)}\nHora local: {time.strftime('%Y-%m-%d %H:%M')}\n"
        f"Alarma local activada: {'sí' if e.alarma else 'no'}\nLecturas actuales: {json.dumps(e.lecturas)}\n"
        f"Lecturas anteriores: {json.dumps(anteriores)}"
    )
    try:
        r = preguntar_ia(texto, e.foto)
        nivel = r["nivel"] if r.get("nivel") in ("normal", "atencion", "peligro") else "atencion"
        pantalla, mensaje = r.get("pantalla", ""), r.get("mensaje", "")
    except Exception as err:  # sin IA la alarma local igual debe avisar
        print("IA no disponible:", err)
        nivel, pantalla, mensaje = ("peligro" if e.alarma else "normal"), "IA sin conexion", f"Lecturas: {json.dumps(e.lecturas)}"

    notificado = debe_avisar(e.proyecto, nivel, e.alarma, ahora)
    if notificado:
        ultimo_aviso[e.proyecto] = ahora
        avisar(f"{'⚠️ ' if nivel == 'peligro' or e.alarma else ''}A3 {e.proyecto}: {nivel}", mensaje, e.foto)
    print(e.proyecto, nivel, pantalla, "| aviso" if notificado else "")
    return {"nivel": nivel, "pantalla": para_pantalla(pantalla), "notificado": notificado}


@app.get("/salud")
def salud():
    return {"ok": True, "llm": LLM}
