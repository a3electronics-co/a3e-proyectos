# Balanza digital con celda de carga

Pesa objetos de hasta 5 kg con una celda de carga, el amplificador HX711 y Arduino UNO, con el peso en pantalla LCD.

Aprenderás cómo una celda de carga convierte el peso en una señal muy pequeña, cómo la amplifica el HX711 y cómo se calibra con un peso conocido.

Sirve para pesar ingredientes, paquetes o muestras de laboratorio, y es un excelente proyecto para entender sensores de precisión.

**Nivel:** Intermedio · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/balanza-digital-arduino

## Código

- [`balanza-digital-arduino.ino`](balanza-digital-arduino.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/balanza-digital-arduino

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Celda de carga 5 kg](https://a3electronics-54165.web.app/producto/celda-carga-5kg) |
| 1 | [Amplificador para celda de carga HX711 (módulo grande)](https://a3electronics-54165.web.app/producto/mod-hx711-5kg) |
| 1 | [Plataforma acrílica para celda de carga](https://a3electronics-54165.web.app/producto/plat-balanza) |
| 1 | [Pantalla LCD 16x2 con adaptador I2C (azul)](https://a3electronics-54165.web.app/producto/lcd-1602-i2c) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- Celda de carga al HX711: rojo a E+, negro a E-, blanco a A- y verde a A+.
- HX711: DT a D3, SCK a D2, VCC a 5V y GND a GND.
- LCD I2C: SDA a A4, SCL a A5, VCC a 5V y GND a GND.

## Pasos

1. Atornilla la celda entre las dos placas de la plataforma.
2. Tara la balanza vacía con la librería HX711.
3. Calibra con un objeto de peso conocido y guarda el factor de escala.
4. Muestra el peso en gramos en la pantalla.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
