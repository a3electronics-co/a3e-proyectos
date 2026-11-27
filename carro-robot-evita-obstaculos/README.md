# Carro robot que evita obstáculos con Arduino

Construye un carro robot con Arduino UNO, driver L298N y sensor ultrasónico HC-SR04 que detecta obstáculos y cambia de dirección.

Aprenderás a controlar dos motores con un puente H, a medir distancias con ultrasonido y a tomar decisiones en el código según lo que el robot detecta.

Es la base de cualquier robot autónomo: con el mismo montaje puedes pasar a seguidor de línea, control por Bluetooth o un robot de competencia.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/carro-robot-evita-obstaculos

## Código

- [`carro-robot-evita-obstaculos.ino`](carro-robot-evita-obstaculos.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/carro-robot-evita-obstaculos

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Chasis de carro robot 2WD redondo doble piso](https://a3electronics-54165.web.app/producto/chasis-2wd) |
| 1 | [Driver de motores L298N doble puente H](https://a3electronics-54165.web.app/producto/drv-l298n) |
| 2 | [Motorreductor TT 3–6 V 1:48](https://a3electronics-54165.web.app/producto/mot-tt-rueda) |
| 1 | [Sensor ultrasónico HC-SR04](https://a3electronics-54165.web.app/producto/sen-hcsr04) |
| 1 | [Portabaterías 2 x 18650 en serie (7.4 V)](https://a3electronics-54165.web.app/producto/bat-holder-2x18650) |
| 1 | [Cables dupont macho-hembra 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mh) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- Portabaterías: positivo a la entrada 12V del L298N y negativo a GND.
- Con el jumper de 5V puesto, salida 5V del L298N al pin 5V del Arduino. Une todas las tierras.
- IN1, IN2, IN3 e IN4 del L298N a los pines D5, D6, D9 y D10.
- HC-SR04: VCC a 5V, GND a GND, TRIG a D7 y ECHO a D8.

## Pasos

1. Fija los motores, el portabaterías y las placas a la base.
2. Haz las conexiones con las baterías desconectadas y revisa la polaridad.
3. Programa la lectura de distancia con pulseIn en el pin ECHO.
4. Si hay un obstáculo a menos de 20 cm, detén el carro, gira y continúa.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
