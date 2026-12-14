# Alarma de movimiento con IA y avisos al celular (ESP32)

Detecta personas con el sensor PIR HC-SR501 y un ESP32: suena la sirena y la IA (Claude, ChatGPT o DeepSeek) te avisa al celular por Telegram según la hora y cuántas veces se activó.

Aprenderás a leer un sensor de presencia, a ajustar su sensibilidad y a activar una sirena, y a conectar tu proyecto a internet para recibir avisos.

La IA evita las falsas alarmas: no es lo mismo una detección a las 3 p. m. con la alarma desarmada que cinco seguidas a las 3 a. m. Arma y desarma con el botón de la placa.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/alarma-movimiento-pir

## Integración con IA

- Cada vez que el PIR detecta movimiento el ESP32 envía al puente de IA cuántas detecciones hubo en los últimos 10 minutos y si la alarma está armada.
- La IA considera la hora y la repetición para decidir si es normal, merece atención o es peligro, y te avisa por Telegram o ntfy.
- Funciona con Claude, ChatGPT o DeepSeek a través del [puente de IA](../puente-ia): las claves de API quedan en tu computador, nunca en la placa.

## Código

- [`alarma-movimiento-pir.ino`](alarma-movimiento-pir.ino)
- [`../puente-ia`](../puente-ia): servidor puente de IA y avisos al celular

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/alarma-movimiento-pir

| Cant. | Componente |
|---|---|
| 1 | [ESP32 DevKit WiFi + Bluetooth 30 pines (CH340, USB-C)](https://a3electronics-54165.web.app/producto/esp32-devkit) |
| 1 | [Sensor de movimiento PIR HC-SR501](https://a3electronics-54165.web.app/producto/sen-pir) |
| 1 | [Módulo buzzer activo KY-012](https://a3electronics-54165.web.app/producto/mod-buzzer-activo) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- PIR: VCC a VIN (5 V), GND a GND y OUT a GPIO27.
- Buzzer: S a GPIO25, + a 3V3 y - a GND.
- El LED azul de la placa (GPIO2) indica alarma armada y el botón BOOT (GPIO0) la arma y desarma, sin cables extra.

## Pasos

1. Ajusta sensibilidad y tiempo con los dos potenciómetros del PIR (tiempo al mínimo).
2. Puente de IA: en tu computador o Raspberry Pi instala Python 3 y, en la carpeta puente-ia del repositorio, ejecuta pip install -r requirements.txt.
3. Define A3_TOKEN (una clave tuya), LLM=claude, chatgpt o deepseek y la clave de API de esa IA; para avisos al celular agrega TELEGRAM_TOKEN y TELEGRAM_CHAT_ID, o NTFY_TOPIC con la app ntfy.
4. Inicia el puente con uvicorn puente:app --host 0.0.0.0 --port 8000 y anota la IP del computador.
5. En el .ino escribe tu Wi-Fi, la IP del puente y el mismo token, y cárgalo al ESP32.
6. Espera un minuto tras energizar: el PIR se calibra solo.
7. Pasa frente al sensor: suena la sirena 5 segundos y te llega el aviso al celular.

> Las APIs de IA cobran por uso: cada detección cuesta una fracción de centavo de dólar. La sirena local funciona aunque no haya Wi-Fi.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
