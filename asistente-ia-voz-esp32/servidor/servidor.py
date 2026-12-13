"""Servidor puente del asistente de IA por voz (A3 Electronics).

Recibe el audio del ESP32-S3 (PCM 16 bits, 16 kHz, mono), lo convierte en texto, se lo pregunta a
Claude o a ChatGPT y devuelve la respuesta hablada (PCM 16 bits, 24 kHz, mono).
Las claves de IA viven solo aquí, nunca en el ESP32.

Variables de entorno:
  A3_TOKEN           el mismo TOKEN del .ino (obligatorio)
  LLM                "claude" (por defecto) o "chatgpt"
  ANTHROPIC_API_KEY  para Claude (o inicia sesión con `ant auth login`)
  OPENAI_API_KEY     para ChatGPT y siempre para voz: transcripción y texto a voz
  CLAUDE_MODEL       por defecto claude-opus-5-5
  OPENAI_MODEL       por defecto gpt-4o-mini

Ejecutar:  uvicorn servidor:app --host 0.0.0.0 --port 8000
"""
import io
import os
import wave

import anthropic
from fastapi import FastAPI, Header, HTTPException, Request
from fastapi.responses import Response
from openai import OpenAI

TOKEN = os.environ["A3_TOKEN"]
LLM = os.getenv("LLM", "claude")
CLAUDE_MODEL = os.getenv("CLAUDE_MODEL", "claude-opus-5-5")
OPENAI_MODEL = os.getenv("OPENAI_MODEL", "gpt-4o-mini")
VOICE = os.getenv("VOICE", "alloy")
SYSTEM = (
    "Eres un asistente de voz en un pequeño robot hecho con un ESP32. Responde en español de Colombia, "
    "en máximo dos frases cortas, sin listas, sin emojis ni markdown: tu respuesta se va a leer en voz alta."
)
# Modelos con respaldo automático del lado del servidor si el modelo principal se niega a responder.
FALLBACK_MODELS = {"claude-opus-5-5", "claude-opus-5", "claude-sonnet-5-5", "claude-fable-5-2", "claude-fable-5-1"}

openai_client = OpenAI()
claude_client = anthropic.Anthropic() if LLM == "claude" else None
history: list[dict] = []  # conversación en memoria; se reinicia al reiniciar el servidor
app = FastAPI()


def to_wav(pcm: bytes, rate: int = 16000) -> bytes:
    buf = io.BytesIO()
    with wave.open(buf, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(pcm)
    return buf.getvalue()


def ask_claude(messages: list[dict]) -> str:
    extra = {"betas": ["server-side-fallback-2026-07-01"], "fallbacks": "default"} if CLAUDE_MODEL in FALLBACK_MODELS else {}
    r = claude_client.beta.messages.create(
        model=CLAUDE_MODEL,
        max_tokens=2000,
        system=SYSTEM,
        messages=messages,
        output_config={"effort": "low"},  # conversación corta: menos espera
        **extra,
    )
    if r.stop_reason == "refusal":
        return "Prefiero no responder eso. ¿Te ayudo con otra cosa?"
    return "".join(b.text for b in r.content if b.type == "text").strip()


def ask_chatgpt(messages: list[dict]) -> str:
    r = openai_client.chat.completions.create(
        model=OPENAI_MODEL,
        messages=[{"role": "system", "content": SYSTEM}, *messages],
    )
    return (r.choices[0].message.content or "").strip()


@app.post("/talk")
async def talk(request: Request, x_token: str | None = Header(None)):
    if x_token != TOKEN:
        raise HTTPException(status_code=401)
    pcm = await request.body()
    if len(pcm) < 8000:
        raise HTTPException(status_code=400, detail="audio muy corto")

    text = openai_client.audio.transcriptions.create(
        model="gpt-4o-mini-transcribe", file=("voz.wav", to_wav(pcm), "audio/wav"), language="es"
    ).text.strip()
    print("Tú:", text)
    if not text:
        text = "(silencio)"

    history.append({"role": "user", "content": text})
    recent = history[-9:]  # últimos turnos; empieza siempre por un mensaje del usuario
    try:
        reply = ask_claude(recent) if LLM == "claude" else ask_chatgpt(recent)
    except Exception:
        history.pop()  # deja la conversación alternada usuario/asistente
        raise
    reply = reply or "No te entendí, ¿me lo repites?"
    history.append({"role": "assistant", "content": reply})
    print("IA:", reply)

    speech = openai_client.audio.speech.create(model="gpt-4o-mini-tts", voice=VOICE, input=reply, response_format="pcm")
    return Response(content=speech.content, media_type="application/octet-stream")
