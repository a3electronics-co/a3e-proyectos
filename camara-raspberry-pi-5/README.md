# Cámara de vigilancia con Raspberry Pi 5

Arma una cámara de seguridad que graba y transmite video por tu red Wi-Fi con Raspberry Pi 5 y la cámara de 5 MP.

Configurarás una Raspberry Pi 5 desde cero, conectarás la cámara por CSI y transmitirás video por tu red Wi-Fi.

Puedes grabar solo cuando detecta movimiento y revisar la cámara desde el celular: una cámara de vigilancia propia, sin mensualidades.

**Nivel:** Avanzado · **Guía completa con plano electrónico:** https://a3electronics-54165.web.app/proyectos/camara-raspberry-pi-5

## Código

- [`camara_vigilancia.py`](camara_vigilancia.py)

## Componentes

Cómpralos todos con un clic en https://a3electronics-54165.web.app/proyectos/camara-raspberry-pi-5

| Cant. | Componente |
|---|---|
| 1 | [Raspberry Pi 5 de 4 GB](https://a3electronics-54165.web.app/producto/rpi-5-4gb) |
| 1 | [Fuente USB-C 27 W para Raspberry Pi 5 (negra)](https://a3electronics-54165.web.app/producto/rpi-fuente-27w) |
| 1 | [Case ABS para Raspberry Pi 5 con ventilador PWM y disipador](https://a3electronics-54165.web.app/producto/rpi5-case-fan) |
| 1 | [Tarjeta microSD 32 GB clase 10](https://a3electronics-54165.web.app/producto/microsd-32) |
| 1 | [Cámara 5 MP para Raspberry Pi 5 / Zero](https://a3electronics-54165.web.app/producto/rpi-camara-5mp) |
| 1 | [Cable micro HDMI a HDMI 1.5 m](https://a3electronics-54165.web.app/producto/rpi-cable-microhdmi) |
| 1 | [Lector de tarjetas microSD USB](https://a3electronics-54165.web.app/producto/lector-microsd) |

## Conexiones

- Cámara al conector CSI de la Raspberry Pi 5 con el cable incluido, contactos hacia el lado indicado.
- Fuente de 27 W al USB-C. Usa el cable micro HDMI solo para la configuración inicial.

## Pasos

1. Graba Raspberry Pi OS en la microSD con el lector USB y Raspberry Pi Imager; activa SSH y Wi-Fi.
2. Monta la Raspberry Pi en el case con ventilador.
3. Prueba la cámara con rpicam-hello.
4. Instala MotionEye o usa rpicam-vid para transmitir y grabar por detección de movimiento.

---
Proyecto de [A3 Electronics](https://a3electronics-54165.web.app), Medellín, Colombia. Licencia MIT.
