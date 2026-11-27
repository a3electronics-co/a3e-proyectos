# Estación meteorológica con ESP32

Mide temperatura, humedad y presión con ESP32, DHT22 y BMP280, y muestra los datos en una pantalla OLED o por Wi-Fi.

Leerás tres variables del clima con dos sensores que comparten el bus I2C y verás los datos en tiempo real en una pantalla OLED.

Como el ESP32 tiene Wi-Fi, puedes llevar las lecturas a tu celular o a una hoja de cálculo y armar tu propio registro del clima en casa o en el colegio.

**Nivel:** Intermedio · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/estacion-meteorologica-esp32

## Código

- [`estacion-meteorologica-esp32.ino`](estacion-meteorologica-esp32.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/estacion-meteorologica-esp32

| Cant. | Componente |
|---|---|
| 1 | [ESP32 DevKit WiFi + Bluetooth 30 pines (CH340, USB-C)](https://a3electronics-54165.web.app/producto/esp32-devkit) |
| 1 | [Sensor de temperatura y humedad DHT22 (AM2302, versión compa](https://a3electronics-54165.web.app/producto/sen-dht22) |
| 1 | [Sensor de presión y temperatura BMP280 (3.3 V)](https://a3electronics-54165.web.app/producto/sen-bmp280) |
| 1 | [Pantalla OLED 0.96" I2C 128x64 (SSD1306)](https://a3electronics-54165.web.app/producto/mod-oled-096) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- BMP280 y OLED comparten el bus I2C: SDA a GPIO21, SCL a GPIO22, VCC a 3V3 y GND a GND.
- DHT22: VCC a 3V3, GND a GND y datos a GPIO4. Si tu sensor no trae resistencia de pull-up, agrega una de 10 kΩ.

## Pasos

1. Monta el ESP32 y los sensores en la protoboard.
2. Instala las librerías de DHT, BMP280 y SSD1306 en Arduino IDE.
3. Lee los sensores cada 30 segundos y muestra los valores en la pantalla.
4. Opcional: publica los datos en una página web servida por el mismo ESP32.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
