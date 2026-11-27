# Carro robot controlado por Bluetooth

Maneja un carro robot desde tu celular con Arduino UNO, módulo Bluetooth HC-06 y driver L298N.

Aprenderás comunicación serial por Bluetooth y control de motores con el L298N, recibiendo comandos desde una app en tu celular.

Es uno de los proyectos más divertidos para empezar en robótica, y sobre la misma base puedes añadir luces, bocina o el sensor de obstáculos.

**Nivel:** Intermedio · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/carro-bluetooth-arduino

## Código

- [`carro-bluetooth-arduino.ino`](carro-bluetooth-arduino.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/carro-bluetooth-arduino

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Chasis de carro robot 2WD redondo doble piso](https://a3electronics-54165.web.app/producto/chasis-2wd) |
| 2 | [Motorreductor TT 3–6 V 1:48](https://a3electronics-54165.web.app/producto/mot-tt-rueda) |
| 1 | [Driver de motores L298N doble puente H](https://a3electronics-54165.web.app/producto/drv-l298n) |
| 1 | [Módulo Bluetooth HC-06 de 4 pines (esclavo)](https://a3electronics-54165.web.app/producto/mod-hc06) |
| 1 | [Portabaterías 2 x 18650 en serie (7.4 V)](https://a3electronics-54165.web.app/producto/bat-holder-2x18650) |
| 2 | [Batería de litio 18650 3.7 V 2600 mAh](https://a3electronics-54165.web.app/producto/bat-18650) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- Portabaterías: positivo a 12V del L298N y negativo a GND; con el jumper de 5V puesto, 5V del L298N al 5V del Arduino.
- IN1 a IN4 del L298N a D5, D6, D9 y D10.
- HC-06: VCC a 5V, GND a GND, TX a D2 y RX a D3 (usa un divisor de voltaje en RX).

## Pasos

1. Arma el chasis con los motores y el portabaterías.
2. Lee los comandos del celular con SoftwareSerial en los pines 2 y 3.
3. Asigna una letra a cada movimiento: F adelante, B atrás, L izquierda, R derecha, S parar.
4. Empareja el celular (clave 1234) y usa una app de control Bluetooth para Arduino.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
