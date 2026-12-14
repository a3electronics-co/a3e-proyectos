# Monitor de plantas con IA (ESP32)

Controla la humedad del suelo y del ambiente de tus plantas con ESP32, sensor capacitivo y DHT11, y recibe consejos de Claude, ChatGPT o DeepSeek para tu planta.

Aprenderás a calibrar un sensor analógico y a convertir sus lecturas en un porcentaje útil, además de medir el ambiente con el DHT11.

Ponlo junto a tus matas y sabrás cuándo regarlas. Cuando estés listo, súmale un relé y una bomba y conviértelo en riego automático.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/monitor-de-plantas-esp32

## Integración con IA

- Cada hora el ESP32 envía la humedad del suelo y del aire al puente de IA, junto con el tipo de planta que escribas en el código.
- La IA te dice en la pantalla qué necesita tu planta y te avisa al celular cuando hay que regarla o moverla.
- Funciona con Claude, ChatGPT o DeepSeek a través del [puente de IA](../puente-ia): las claves de API quedan en tu computador, nunca en la placa.

## Código

- [`monitor-de-plantas-esp32.ino`](monitor-de-plantas-esp32.ino)
- [`../puente-ia`](../puente-ia): servidor puente de IA y avisos al celular

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/monitor-de-plantas-esp32

| Cant. | Componente |
|---|---|
| 1 | [ESP32 DevKit WiFi + Bluetooth 30 pines (CH340, USB-C)](https://a3electronics-54165.web.app/producto/esp32-devkit) |
| 1 | [Sensor de humedad de suelo capacitivo V2.0](https://a3electronics-54165.web.app/producto/sen-soil-cap) |
| 1 | [Sensor de temperatura y humedad DHT11 (módulo KY-015)](https://a3electronics-54165.web.app/producto/sen-dht11) |
| 1 | [Pantalla OLED 0.96" I2C 128x64 (SSD1306)](https://a3electronics-54165.web.app/producto/mod-oled-096) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- Sensor de suelo: VCC a 3V3, GND a GND y salida analógica a GPIO34.
- DHT11: VCC a 3V3, GND a GND y datos a GPIO4.
- OLED: SDA a GPIO21, SCL a GPIO22, VCC a 3V3 y GND a GND.

## Pasos

1. Calibra el sensor: anota la lectura en aire seco y en agua.
2. Convierte la lectura a porcentaje entre esos dos valores.
3. Muestra humedad del suelo, temperatura y humedad ambiente en la pantalla.
4. Define un umbral y muestra un aviso cuando la planta necesite agua.
5. Puente de IA: en tu computador o Raspberry Pi instala Python 3 y, en la carpeta puente-ia del repositorio, ejecuta pip install -r requirements.txt.
6. Define A3_TOKEN (una clave tuya), LLM=claude, chatgpt o deepseek y la clave de API de esa IA; para avisos al celular agrega TELEGRAM_TOKEN y TELEGRAM_CHAT_ID, o NTFY_TOPIC con la app ntfy.
7. Inicia el puente con uvicorn puente:app --host 0.0.0.0 --port 8000 y anota la IP del computador.
8. En el .ino escribe tu Wi-Fi, la IP del puente y el mismo token, y cárgalo al ESP32.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
