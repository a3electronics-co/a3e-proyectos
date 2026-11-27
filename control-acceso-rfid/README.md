# Control de acceso con RFID y Arduino

Abre un cerrojo de demostración con una tarjeta RFID usando Arduino UNO, lector RC522, servomotor y pantalla LCD.

Trabajarás con lectura de tarjetas RFID por SPI, control de un servomotor y mensajes en pantalla LCD, todo en un mismo programa.

Es un proyecto ideal para ferias de ciencia y para entender cómo funcionan los torniquetes, los parqueaderos y las puertas con tarjeta.

**Nivel:** Intermedio · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/control-acceso-rfid

## Código

- [`control-acceso-rfid.ino`](control-acceso-rfid.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/control-acceso-rfid

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Kit RFID RC522 13.56 MHz con tarjeta y llavero](https://a3electronics-54165.web.app/producto/mod-rc522) |
| 1 | [Servomotor SG90 9 g 180°](https://a3electronics-54165.web.app/producto/servo-sg90) |
| 1 | [Pantalla LCD 16x2 con adaptador I2C (azul)](https://a3electronics-54165.web.app/producto/lcd-1602-i2c) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- RC522: 3.3V a 3.3V (nunca a 5V), RST a D9, SDA a D10, MOSI a D11, MISO a D12 y SCK a D13.
- Servo: señal a D6, positivo a 5V y negativo a GND.
- LCD I2C: SDA a A4, SCL a A5, VCC a 5V y GND a GND.

## Pasos

1. Lee el identificador de la tarjeta y del llavero con la librería MFRC522.
2. Guarda en el programa los identificadores autorizados.
3. Si la tarjeta coincide, mueve el servo y muestra "Acceso permitido".
4. Devuelve el servo a su posición tras unos segundos.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
