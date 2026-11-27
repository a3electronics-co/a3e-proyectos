# Reproductor MP3 con Arduino Nano

Reproduce música y sonidos desde una tarjeta microSD con el módulo DFPlayer, un parlante y botones para cambiar de canción.

Controlarás el módulo DFPlayer por serial para reproducir archivos de una microSD, con botones para navegar entre canciones.

Úsalo para música, efectos de sonido en juguetes y maquetas, o mensajes de voz en un timbre o en una alarma.

**Nivel:** Principiante · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/reproductor-mp3-arduino

## Código

- [`reproductor-mp3-arduino.ino`](reproductor-mp3-arduino.ino)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/reproductor-mp3-arduino

| Cant. | Componente |
|---|---|
| 1 | [Arduino Nano V3 compatible (CH340, mini USB)](https://a3electronics-54165.web.app/producto/ard-nano) |
| 1 | [Cable USB A a mini USB 1 m](https://a3electronics-54165.web.app/producto/cab-mini-usb) |
| 1 | [Módulo reproductor MP3 con microSD (MP3-TF-16P)](https://a3electronics-54165.web.app/producto/mod-mp3-df) |
| 1 | [Parlante 8 Ω 3 W](https://a3electronics-54165.web.app/producto/parlante-8ohm-3w) |
| 1 | [Tarjeta microSD 32 GB clase 10](https://a3electronics-54165.web.app/producto/microsd-32) |
| 3 | [Pulsador táctil 12x12 mm](https://a3electronics-54165.web.app/producto/pulsador-12mm) |
| 1 | [Protoboard 830 puntos](https://a3electronics-54165.web.app/producto/her-proto-830) |
| 1 | [Cables dupont macho-macho 20 cm x40](https://a3electronics-54165.web.app/producto/cab-dupont-mm) |

## Conexiones

- DFPlayer: VCC a 5V, GND a GND, TX a D10 y RX a D11 con una resistencia de 1 kΩ en serie.
- Parlante a SPK1 y SPK2 del DFPlayer.
- Pulsadores entre D2, D3 y D4 y GND (usa INPUT_PULLUP).

## Pasos

1. Copia los MP3 a la microSD en una carpeta mp3 con nombres 0001.mp3, 0002.mp3…
2. Instala la librería DFRobotDFPlayerMini.
3. Asigna los botones a anterior, reproducir/pausa y siguiente.
4. Ajusta el volumen por software entre 0 y 30.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
