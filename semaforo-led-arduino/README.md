# Semáforo con LEDs y Arduino

Tu primer proyecto con Arduino UNO: un semáforo con LEDs rojo, amarillo y verde que cambia solo, montado en protoboard.

Es el primer paso ideal: salidas digitales, resistencias limitadoras y tiempos con delay, sin módulos complicados.

En una tarde entiendes la lógica de un semáforo real y puedes ampliarlo con un pulsador para el paso peatonal o con un segundo semáforo sincronizado.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/semaforo-led-arduino

## Código

- [`semaforo-led-arduino.ino`](semaforo-led-arduino.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/semaforo-led-arduino

| Cant. | Componente |
|---|---|
| 1 | [Arduino UNO R3 compatible SMD (CH340)](https://a3electronics-54165.web.app/producto/ard-uno-r3) |
| 1 | [Cable USB A a USB B 1 m](https://a3electronics-54165.web.app/producto/cab-usb-b) |
| 1 | [Kit 100 LEDs 5 mm surtidos (5 colores)](https://a3electronics-54165.web.app/producto/led-kit-5mm) |
| 1 | [Resistencia 220 Ω 1/4 W x100](https://a3electronics-54165.web.app/producto/res-220-100) |
| 1 | [Protoboard 400 puntos](https://a3electronics-54165.web.app/producto/proto-400) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- LED rojo, amarillo y verde: ánodo (pata larga) a D10, D9 y D8 a través de una resistencia de 220 Ω cada uno.
- Cátodos (pata corta) a la línea de GND de la protoboard, y esa línea a GND del Arduino.

## Pasos

1. Monta los tres LEDs con sus resistencias en la protoboard.
2. Declara los pines 8, 9 y 10 como salida.
3. Enciende verde 5 s, amarillo 2 s y rojo 5 s con digitalWrite y delay, en un ciclo.
4. Reto: agrega un pulsador para el paso peatonal.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
