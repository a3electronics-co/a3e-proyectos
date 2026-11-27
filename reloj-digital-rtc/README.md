# Reloj digital con módulo RTC

Un reloj que no se atrasa ni pierde la hora al desconectarse: Arduino Nano, reloj de tiempo real DS3231 y display TM1637.

Usarás un reloj de tiempo real con pila, que guarda la hora aunque desconectes el Arduino, y un display de 7 segmentos de cuatro dígitos.

Con un buzzer lo conviertes en despertador, y el mismo módulo RTC te sirve para cualquier proyecto que necesite registrar la hora.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/reloj-digital-rtc

## Código

- [`reloj-digital-rtc.ino`](reloj-digital-rtc.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/reloj-digital-rtc

| Cant. | Componente |
|---|---|
| 1 | [Arduino Nano V3 compatible (CH340, mini USB)](https://a3electronics-54165.web.app/producto/ard-nano) |
| 1 | [Cable USB A a mini USB 1 m](https://a3electronics-54165.web.app/producto/cab-mini-usb) |
| 1 | [Reloj de tiempo real DS3231 con EEPROM y pila](https://a3electronics-54165.web.app/producto/mod-rtc-ds3231) |
| 1 | [Display 7 segmentos 4 dígitos TM1637](https://a3electronics-54165.web.app/producto/tm1637-4d) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- DS3231: SDA a A4, SCL a A5, VCC a 5V y GND a GND.
- TM1637: CLK a D2, DIO a D3, VCC a 5V y GND a GND.

## Pasos

1. Instala las librerías RTClib y TM1637Display.
2. Ajusta la hora una sola vez con rtc.adjust y vuelve a cargar el programa sin esa línea.
3. Muestra horas y minutos y haz parpadear los dos puntos cada segundo.
4. Reto: agrega un buzzer para tener una alarma.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
