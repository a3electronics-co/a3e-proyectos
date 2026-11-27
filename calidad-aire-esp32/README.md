# Monitor de calidad del aire con ESP32

Vigila gases, temperatura y humedad de tu casa u oficina con ESP32, sensor MQ-135, DHT22 y pantalla OLED.

Medirás la presencia de gases con el MQ-135, la temperatura y la humedad con el DHT22, y mostrarás todo en una pantalla OLED.

Te ayuda a saber cuándo ventilar una habitación u oficina, y con el Wi-Fi del ESP32 puedes guardar el historial y recibir alertas.

**Nivel:** Intermedio · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/calidad-aire-esp32

## Código

- [`calidad-aire-esp32.ino`](calidad-aire-esp32.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/calidad-aire-esp32

| Cant. | Componente |
|---|---|
| 1 | [ESP32 DevKit WiFi + Bluetooth 30 pines (CH340, USB-C)](https://a3electronics-54165.web.app/producto/esp32-devkit) |
| 1 | [Sensor de calidad del aire MQ-135](https://a3electronics-54165.web.app/producto/sen-mq135) |
| 1 | [Sensor de temperatura y humedad DHT22 (AM2302, versión compa](https://a3electronics-54165.web.app/producto/sen-dht22) |
| 1 | [Pantalla OLED 0.96" I2C 128x64 (SSD1306)](https://a3electronics-54165.web.app/producto/mod-oled-096) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- MQ-135: VCC a VIN (5 V), GND a GND y salida analógica a GPIO34 con un divisor de voltaje para no pasar de 3.3 V.
- DHT22: VCC a 3V3, GND a GND y datos a GPIO4.
- OLED: SDA a GPIO21, SCL a GPIO22, VCC a 3V3 y GND a GND.

## Pasos

1. Deja el MQ-135 encendido 24 horas la primera vez para estabilizarlo.
2. Toma como referencia la lectura con aire limpio.
3. Muestra en pantalla el nivel relativo del aire, la temperatura y la humedad.
4. Muestra un aviso cuando el nivel suba sobre la referencia.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
