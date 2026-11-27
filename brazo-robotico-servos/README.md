# Brazo robótico con servos y joystick

Arma un brazo robótico de 4 ejes en acrílico y contrólalo con dos joysticks y Arduino UNO.

Coordinarás cuatro servomotores con dos joysticks analógicos y aprenderás por qué los servos necesitan su propia fuente de alimentación.

Es un proyecto de nivel avanzado que enseña los principios de los brazos industriales y te deja grabar y repetir movimientos.

**Nivel:** Avanzado · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/brazo-robotico-servos

## Código

- [`brazo-robotico-servos.ino`](brazo-robotico-servos.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/brazo-robotico-servos

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Kit brazo robótico acrílico 4 DOF](https://a3electronics-54165.web.app/producto/brazo-robotico-4dof) |
| 4 | [Servomotor MG90S 180° engranajes metálicos](https://a3electronics-54165.web.app/producto/servo-mg90s) |
| 2 | [Módulo joystick analógico KY-023](https://a3electronics-54165.web.app/producto/mod-joystick) |
| 1 | [Fuente para protoboard MB102 3.3 V / 5 V](https://a3electronics-54165.web.app/producto/pwr-mb102) |
| 1 | [Fuente adaptador 12 V 2 A plug 5.5 x 2.1 mm](https://a3electronics-54165.web.app/producto/pwr-adapt-12v2a) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- Servos: señal a D3, D5, D6 y D9; alimentación a la salida de 5 V de la fuente MB102, nunca al 5V del Arduino.
- Une GND de la fuente MB102 con GND del Arduino.
- Joysticks: VRx y VRy a A0, A1, A2 y A3; VCC a 5V y GND a GND.

## Pasos

1. Centra cada servo en 90° antes de atornillarlo al brazo.
2. Arma la base, el hombro, el codo y la pinza siguiendo el plano del kit.
3. Lee los joysticks y mueve cada servo unos grados por ciclo para un control suave.
4. Limita el recorrido de la pinza por software para no forzar los servos.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
