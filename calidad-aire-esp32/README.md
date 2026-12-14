# Detector de gases con alarma e IA (ESP32)

Detecta fugas de gas, humo y aire contaminado con ESP32, MQ-2 y MQ-135: suena una alarma al instante y Claude, ChatGPT o DeepSeek te avisa al celular qué pasa y qué hacer.

El MQ-2 detecta gas propano, gas natural y humo; el MQ-135 mide la calidad del aire, y el DHT22 la temperatura y la humedad. Todo se ve en una pantalla OLED.

Si el gas sube, el buzzer suena de inmediato, aunque no haya Wi-Fi. Al mismo tiempo el ESP32 envía las lecturas a la IA, que las compara con las anteriores y te manda un mensaje al celular con lo que está pasando y qué hacer.

**Nivel:** Intermedio · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/calidad-aire-esp32

## Integración con IA

- Cada 10 minutos, y al instante si se dispara la alarma, el ESP32 envía las lecturas al puente de IA.
- La IA revisa la tendencia (no solo el último valor) y responde con un nivel: normal, atención o peligro, un texto corto para la pantalla y un mensaje para tu celular.
- Con atención o peligro recibes el aviso por Telegram o ntfy, como máximo uno cada 5 minutos para no llenarte de mensajes.
- Funciona con Claude, ChatGPT o DeepSeek a través del [puente de IA](../puente-ia): las claves de API quedan en tu computador, nunca en la placa.

## Código

- [`calidad-aire-esp32.ino`](calidad-aire-esp32.ino)
- [`../puente-ia`](../puente-ia): servidor puente de IA y avisos al celular

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/calidad-aire-esp32

| Cant. | Componente |
|---|---|
| 1 | [ESP32 DevKit WiFi + Bluetooth 30 pines (CH340, USB-C)](https://a3electronics-54165.web.app/producto/esp32-devkit) |
| 1 | [Sensor de gas y humo MQ-2](https://a3electronics-54165.web.app/producto/sen-mq2) |
| 1 | [Sensor de calidad del aire MQ-135](https://a3electronics-54165.web.app/producto/sen-mq135) |
| 1 | [Sensor de temperatura y humedad DHT22 (AM2302)](https://a3electronics-54165.web.app/producto/sen-dht22) |
| 1 | [Pantalla OLED 0.96" I2C 128x64 (SSD1306)](https://a3electronics-54165.web.app/producto/mod-oled-096) |
| 1 | [Módulo buzzer activo KY-012](https://a3electronics-54165.web.app/producto/mod-buzzer-activo) |
| 1 | [Kit 600 resistencias 1/4 W 1 % (30 valores)](https://a3electronics-54165.web.app/producto/res-kit-600) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- MQ-2: VCC a VIN (5 V), GND a GND y AOUT a GPIO35 con un divisor de 10 kΩ y 20 kΩ para no pasar de 3.3 V.
- MQ-135: VCC a VIN (5 V), GND a GND y AOUT a GPIO34 con otro divisor de 10 kΩ y 20 kΩ.
- DHT22: VCC a 3V3, GND a GND y datos a GPIO4.
- Buzzer: S a GPIO25, + a 3V3 y - a GND.
- OLED: SDA a GPIO21, SCL a GPIO22, VCC a 3V3 y GND a GND.

## Pasos

1. Deja los sensores MQ encendidos 24 horas la primera vez para estabilizarlos.
2. Puente de IA: en tu computador o Raspberry Pi instala Python 3 y, en la carpeta puente-ia del repositorio, ejecuta pip install -r requirements.txt.
3. Define A3_TOKEN (una clave tuya), LLM=claude, chatgpt o deepseek y la clave de API de esa IA; para avisos al celular agrega TELEGRAM_TOKEN y TELEGRAM_CHAT_ID, o NTFY_TOPIC con la app ntfy.
4. Inicia el puente con uvicorn puente:app --host 0.0.0.0 --port 8000 y anota la IP del computador.
5. En el .ino escribe tu Wi-Fi, la IP del puente y el mismo token, y cárgalo al ESP32.
6. Enciende el detector con aire limpio: toma esa lectura como referencia durante el primer minuto.
7. Prueba la alarma acercando (sin encender) un encendedor de gas al MQ-2: el buzzer suena y te llega el aviso.

> Proyecto educativo: no reemplaza un detector de gas certificado. La alarma local no depende de la IA ni del Wi-Fi. Las APIs de IA cobran por uso: un reporte cada 10 minutos cuesta centavos de dólar al mes.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
