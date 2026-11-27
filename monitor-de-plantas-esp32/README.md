# Monitor de plantas con ESP32

Controla la humedad del suelo y del ambiente de tus plantas con ESP32, sensor capacitivo, DHT11 y pantalla OLED.

Aprenderás a calibrar un sensor analógico y a convertir sus lecturas en un porcentaje útil, además de medir el ambiente con el DHT11.

Ponlo junto a tus matas y sabrás cuándo regarlas. Cuando estés listo, súmale un relé y una bomba y conviértelo en riego automático.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/monitor-de-plantas-esp32

## Código

- [`monitor-de-plantas-esp32.ino`](monitor-de-plantas-esp32.ino)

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

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
