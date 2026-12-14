# Riego automático con IA (ESP32)

Riega tus plantas solo cuando la tierra está seca: ESP32, sensor de humedad capacitivo, relé y mini bomba sumergible, y la IA te avisa si el tanque se vació o algo falla.

Combinarás un sensor de humedad, un relé y una bomba de agua para que el ESP32 decida solo cuándo regar.

Tus plantas se riegan aunque estés de viaje, y con el Wi-Fi del ESP32 puedes ver la humedad desde el celular y ajustar el umbral.

**Nivel:** Intermedio · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/riego-automatico-esp32

## Integración con IA

- El ESP32 decide solo cuándo regar. Después de cada riego, y cada hora, envía el historial al puente de IA.
- La IA detecta lo raro: si riega muy seguido puede ser el tanque vacío, una fuga o el sensor fuera de la tierra, y te avisa al celular.
- Seguridad local: si riega más de 4 veces en una hora, el ESP32 se bloquea solo y te avisa.
- Funciona con Claude, ChatGPT o DeepSeek a través del [puente de IA](../puente-ia): las claves de API quedan en tu computador, nunca en la placa.

## Código

- [`riego-automatico-esp32.ino`](riego-automatico-esp32.ino)
- [`../puente-ia`](../puente-ia): servidor puente de IA y avisos al celular

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/riego-automatico-esp32

| Cant. | Componente |
|---|---|
| 1 | [ESP32 DevKit WiFi + Bluetooth 30 pines (CH340, USB-C)](https://a3electronics-54165.web.app/producto/esp32-devkit) |
| 1 | [Sensor de humedad de suelo capacitivo V2.0](https://a3electronics-54165.web.app/producto/sen-soil-cap) |
| 1 | [Módulo relé 1 canal 5 V (KY-019)](https://a3electronics-54165.web.app/producto/mod-rele-1) |
| 1 | [Mini bomba de agua sumergible 3–5 V](https://a3electronics-54165.web.app/producto/bomba-sumergible) |
| 1 | [Manguera de silicona 5 mm para mini bomba (1 m)](https://a3electronics-54165.web.app/producto/manguera-silicona-5mm) |
| 1 | [Portapilas 2 x AA](https://a3electronics-54165.web.app/producto/portapilas-2aa) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- Sensor de suelo: VCC a 3V3, GND a GND y salida analógica a GPIO34.
- Relé: VCC a VIN (5 V del USB), GND a GND e IN a GPIO26.
- Bomba: positivo del portapilas al común (COM) del relé, NO del relé al positivo de la bomba y negativo de la bomba al negativo del portapilas.

## Pasos

1. Calibra el sensor: anota la lectura con tierra seca y con tierra regada.
2. Si la humedad baja del umbral, activa el relé 3 segundos y espera un minuto antes de volver a medir.
3. Sumerge la bomba en el tanque y lleva la manguera hasta la maceta.
4. Puente de IA: en tu computador o Raspberry Pi instala Python 3 y, en la carpeta puente-ia del repositorio, ejecuta pip install -r requirements.txt.
5. Define A3_TOKEN (una clave tuya), LLM=claude, chatgpt o deepseek y la clave de API de esa IA; para avisos al celular agrega TELEGRAM_TOKEN y TELEGRAM_CHAT_ID, o NTFY_TOPIC con la app ntfy.
6. Inicia el puente con uvicorn puente:app --host 0.0.0.0 --port 8000 y anota la IP del computador.
7. En el .ino escribe tu Wi-Fi, la IP del puente y el mismo token, y cárgalo al ESP32.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
