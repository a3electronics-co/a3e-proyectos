# Alarma de movimiento con sensor PIR

Detecta personas con el sensor PIR HC-SR501 y activa un buzzer y un LED con Arduino UNO. Ideal para cuartos, bodegas y puertas.

Aprenderás a leer un sensor de presencia, a ajustar su sensibilidad y su tiempo de disparo, y a activar alertas sonoras y visuales.

Sirve para vigilar un cuarto, una bodega o la puerta de entrada, y puedes completarlo con RFID para armarla y desarmarla.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/alarma-movimiento-pir

## Código

- [`alarma-movimiento-pir.ino`](alarma-movimiento-pir.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/alarma-movimiento-pir

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Sensor de movimiento PIR HC-SR501](https://a3electronics-54165.web.app/producto/sen-pir) |
| 1 | [Buzzer activo 5 V](https://a3electronics-54165.web.app/producto/buzzer-activo-5v) |
| 1 | [Kit 100 LEDs 5 mm surtidos (5 colores)](https://a3electronics-54165.web.app/producto/led-kit-5mm) |
| 1 | [Resistencia 220 Ω 1/4 W x100](https://a3electronics-54165.web.app/producto/res-220-100) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- PIR: VCC a 5V, GND a GND y OUT a D2.
- Buzzer activo: positivo a D8 y negativo a GND.
- LED: ánodo a D13 a través de una resistencia de 220 Ω, cátodo a GND.

## Pasos

1. Espera un minuto tras energizar: el PIR se calibra solo.
2. Ajusta sensibilidad y tiempo con los dos potenciómetros del sensor.
3. Cuando D2 pase a HIGH, enciende buzzer y LED durante unos segundos.
4. Reto: arma y desarma la alarma con un llavero RFID.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
