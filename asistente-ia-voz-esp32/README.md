# Asistente de IA por voz con ESP32-S3 (Claude o ChatGPT)

Construye tu propio asistente que escucha, piensa con Claude o ChatGPT y responde con voz, con un ESP32-S3, micrófono I2S INMP441, amplificador MAX98357 y pantalla redonda con carita.

Mantienes presionado el botón, hablas y sueltas. El ESP32-S3 graba tu voz y la envía por Wi-Fi a un servidor puente en tu computador o Raspberry Pi. El servidor convierte la voz en texto, se lo pregunta al modelo de IA que elijas y devuelve la respuesta hablada, que suena en el parlante.

Las claves de IA quedan solo en el servidor, nunca en el ESP32: es la forma segura de hacerlo en un colegio o laboratorio.

**Nivel:** Avanzado · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/asistente-ia-voz-esp32

## Código

- [`asistente-ia-voz-esp32.ino`](asistente-ia-voz-esp32.ino): firmware del ESP32-S3 (Arduino IDE 2, placas esp32 de Espressif 3.x).
- [`servidor/servidor.py`](servidor/servidor.py): servidor puente en Python (FastAPI) que habla con Claude o ChatGPT.
- [`servidor/requirements.txt`](servidor/requirements.txt)

## Cómo funciona

```
[INMP441] --I2S--> [ESP32-S3] --Wi-Fi, HTTP POST audio PCM 16 kHz--> [servidor.py]
                                                                        |  voz a texto (gpt-4o-mini-transcribe)
                                                                        |  respuesta (Claude o ChatGPT)
                                                                        |  texto a voz (gpt-4o-mini-tts, PCM 24 kHz)
[parlante] <--[MAX98357]<--I2S-- [ESP32-S3] <------- audio de respuesta ---+
```

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/asistente-ia-voz-esp32

| Cant. | Componente |
|---|---|
| 1 | ESP32-S3 SuperMini (o cualquier ESP32-S3 con PSRAM) |
| 1 | Micrófono MEMS I2S INMP441 |
| 1 | Amplificador I2S MAX98357A 3 W |
| 1 | Parlante 4–8 Ω 3 W 40 mm |
| 1 | Pantalla redonda 1.28" GC9A01 240x240 (opcional) |
| 1 | Protoboard 830 puntos |
| 1 | Cables dupont macho-macho y macho-hembra |
| 1 | Cable USB-C de datos |

## Pinout

| Módulo | Pin del módulo | ESP32-S3 SuperMini |
|---|---|---|
| INMP441 | VDD | 3V3 |
| INMP441 | GND y L/R | GND (L/R a GND = canal izquierdo) |
| INMP441 | SCK | GPIO4 |
| INMP441 | WS | GPIO5 |
| INMP441 | SD | GPIO6 |
| MAX98357A | VIN | 5V |
| MAX98357A | GND | GND |
| MAX98357A | BCLK | GPIO7 |
| MAX98357A | LRC | GPIO8 |
| MAX98357A | DIN | GPIO9 |
| MAX98357A | + / - | Parlante |
| GC9A01 | VCC / GND | 3V3 / GND |
| GC9A01 | SCL | GPIO12 |
| GC9A01 | SDA | GPIO11 |
| GC9A01 | CS | GPIO10 |
| GC9A01 | DC | GPIO3 |
| GC9A01 | RST | GPIO2 |
| Botón para hablar | BOOT de la placa | GPIO0 |

Si usas una placa ESP32-S3 DevKit N16R8, los mismos números de GPIO sirven; no uses GPIO35–37 (los ocupa la PSRAM).

## Pasos

### 1. Servidor puente (computador o Raspberry Pi en la misma red Wi-Fi)

```bash
cd servidor
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt

export A3_TOKEN="cambia-este-token"      # el mismo del .ino
export OPENAI_API_KEY="sk-..."           # siempre: voz a texto y texto a voz
export LLM=claude                        # o chatgpt
export ANTHROPIC_API_KEY="sk-ant-..."    # para Claude (o: ant auth login)

uvicorn servidor:app --host 0.0.0.0 --port 8000
```

- Claude usa por defecto `claude-opus-5-5` con esfuerzo bajo para responder rápido. Cámbialo con `CLAUDE_MODEL` (por ejemplo `claude-haiku-5-5`, más barato).
- ChatGPT usa `gpt-4o-mini` por defecto. Cámbialo con `OPENAI_MODEL`.
- Claude no convierte voz en texto ni texto en voz, por eso la voz siempre pasa por la API de OpenAI.
- Busca la IP del computador (`ipconfig` en Windows, `ifconfig` en macOS o Linux) y ponla en `SERVER_URL`.

### 2. ESP32-S3

1. En Arduino IDE 2 instala el gestor de placas **esp32** de Espressif (3.x) y las librerías **Adafruit GC9A01A** y **Adafruit GFX**.
2. Elige la placa **ESP32S3 Dev Module**, PSRAM **QSPI PSRAM** (SuperMini) u **OPI PSRAM** (N16R8) y USB CDC On Boot **Enabled**.
3. Pon tu Wi-Fi, `SERVER_URL` y `TOKEN` al inicio del `.ino` y cárgalo.
4. Abre el monitor serie a 115200: debe mostrar la IP del ESP32.

### 3. Habla

Mantén presionado **BOOT**, habla (hasta 8 segundos) y suelta. La pantalla muestra Escuchando, Pensando y Hablando.

## Ideas para seguir

- Cambia la personalidad en `SYSTEM` del servidor: profesor de matemáticas, guía de museo, tutor de inglés.
- Agrega un servo o LEDs y pide al modelo que responda con una orden que el ESP32 ejecute.
- Pon el servidor en una Raspberry Pi 5 para que el robot no dependa del computador.

## Problemas comunes

- **"Sin PSRAM" en la pantalla:** activa la PSRAM en Herramientas > PSRAM.
- **Error servidor:** revisa la IP, que el computador y el ESP32 estén en la misma red y que el firewall permita el puerto 8000.
- **Se escucha muy bajo o con ruido:** acerca el micrófono, aleja el parlante del micrófono o cambia `>> 14` por `>> 13` en `record()`.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
