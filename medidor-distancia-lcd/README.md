# Medidor de distancia con pantalla LCD

Mide distancias de 2 a 400 cm con el sensor ultrasónico HC-SR04 y muéstralas en una pantalla LCD 16x2 I2C con Arduino UNO.

Usarás el sensor ultrasónico para medir el tiempo del eco y convertirlo en centímetros, y mostrarás el resultado en una pantalla LCD por I2C.

Funciona como metro digital, sensor de parqueo o medidor de nivel de un tanque cambiando solo unas líneas de código.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/medidor-distancia-lcd

## Código

- [`medidor-distancia-lcd.ino`](medidor-distancia-lcd.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/medidor-distancia-lcd

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Sensor ultrasónico HC-SR04](https://a3electronics-54165.web.app/producto/sen-hcsr04) |
| 1 | [Pantalla LCD 16x2 con adaptador I2C (azul)](https://a3electronics-54165.web.app/producto/lcd-1602-i2c) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- HC-SR04: VCC a 5V, GND a GND, TRIG a D7 y ECHO a D8.
- LCD I2C: SDA a A4, SCL a A5, VCC a 5V y GND a GND.

## Pasos

1. Instala la librería LiquidCrystal_I2C y busca la dirección de la pantalla (0x27 o 0x3F).
2. Envía un pulso de 10 µs en TRIG y mide el eco con pulseIn.
3. Convierte el tiempo a centímetros: distancia = tiempo / 58.
4. Muestra el valor en la pantalla cada 200 ms.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
