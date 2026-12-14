# Puente de IA para proyectos de electrónica

Servidor pequeño que conecta los proyectos de A3 Electronics (ESP32 y Raspberry Pi) con **Claude**, **ChatGPT** o **DeepSeek**, y te avisa al celular por **Telegram** o **ntfy**.

```
 ESP32 / Raspberry Pi  --Wi-Fi-->  puente-ia (tu PC o Raspberry Pi)  -->  Claude / ChatGPT / DeepSeek
        ^                                   |
        +---- texto corto para la pantalla -+-->  Telegram / ntfy (tu celular)
```

- La placa envía sus lecturas a `POST /evento`. El puente guarda las últimas 12 de cada proyecto y se las pasa a la IA para que vea la **tendencia**, no solo el último valor.
- La IA responde un JSON con `nivel` (`normal`, `atencion` o `peligro`), `pantalla` (texto corto sin tildes para la OLED) y `mensaje` (para tu celular).
- Si el nivel no es normal, o la placa activó su alarma local, te llega el aviso. Máximo uno cada 5 minutos por proyecto (`ESPERA_AVISOS`).
- Si la IA no responde y la placa tiene la alarma activada, el aviso sale igual con las lecturas.
- Las claves de API viven solo aquí, nunca en la placa.

## Instalación

```bash
cd puente-ia
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt

export A3_TOKEN="una-clave-larga-tuya"   # la misma en cada .ino
export LLM=claude                        # claude, chatgpt o deepseek
export ANTHROPIC_API_KEY=...             # o OPENAI_API_KEY, o DEEPSEEK_API_KEY
export TELEGRAM_TOKEN=... TELEGRAM_CHAT_ID=...   # opcional: avisos por Telegram
export NTFY_TOPIC=mi-casa-a3-8f2k               # opcional: avisos con la app ntfy

uvicorn puente:app --host 0.0.0.0 --port 8000
```

Comprueba que funciona abriendo `http://IP-DEL-PC:8000/salud`.

### Avisos por Telegram

1. En Telegram habla con **@BotFather**, envía `/newbot` y copia el token: es `TELEGRAM_TOKEN`.
2. Escríbele cualquier cosa a tu bot y abre `https://api.telegram.org/bot<TOKEN>/getUpdates`: el número en `"chat":{"id":...}` es `TELEGRAM_CHAT_ID`.

### Avisos con ntfy

Instala la app **ntfy** en el celular, suscríbete a un tema con un nombre difícil de adivinar y ponlo en `NTFY_TOPIC`. Cualquiera que sepa el nombre puede leer el tema.

## Qué IA usar

| `LLM` | Clave | Modelo por defecto | Fotos (cámara) |
|---|---|---|---|
| `claude` | `ANTHROPIC_API_KEY` | `claude-opus-5-5` (`CLAUDE_MODEL`) | Sí |
| `chatgpt` | `OPENAI_API_KEY` | `gpt-4o-mini` (`OPENAI_MODEL`) | Sí |
| `deepseek` | `DEEPSEEK_API_KEY` | `deepseek-chat` (`DEEPSEEK_MODEL`) | No |

Todas cobran por uso. Un proyecto que reporta cada 10 minutos gasta centavos de dólar al mes.

## Proyectos que lo usan

| Proyecto | `proyecto` en el .ino |
|---|---|
| [Detector de gases con alarma e IA](../calidad-aire-esp32) | `detector-gases` |
| [Alarma de movimiento con IA](../alarma-movimiento-pir) | `alarma-pir` |
| [Estación meteorológica con IA](../estacion-meteorologica-esp32) | `estacion-meteorologica` |
| [Monitor de plantas con IA](../monitor-de-plantas-esp32) | `monitor-plantas` |
| [Riego automático con IA](../riego-automatico-esp32) | `riego-automatico` |
| [Cámara de vigilancia con IA](../camara-raspberry-pi-5) | `camara-vigilancia` |

Para tu propio proyecto, copia el bloque "Puente de IA" de cualquier `.ino`, cambia `PROYECTO` y agrega una línea en el diccionario `PROYECTOS` de `puente.py` que explique qué miden tus sensores.

## Pruebas

```bash
A3_TOKEN=x python test_puente.py
```

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
