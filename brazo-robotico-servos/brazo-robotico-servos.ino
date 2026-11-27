// Brazo robótico de 4 servos controlado con dos joysticks en Arduino UNO.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/brazo-robotico-servos
// Servos en D3 (base), D5 (hombro), D6 (codo), D9 (pinza), alimentados por la fuente MB102 (GND común).
// Joystick 1: A0, A1. Joystick 2: A2, A3.

#include <Servo.h>

Servo servos[4];
const int PIN_SERVO[4] = { 3, 5, 6, 9 };
const int PIN_JOY[4]   = { A0, A1, A2, A3 };
const int MIN_ANG[4]   = { 0, 20, 20, 30 };    // límites para no forzar la mecánica
const int MAX_ANG[4]   = { 180, 160, 160, 90 };  // pinza: 30 abierta, 90 cerrada
float angulo[4] = { 90, 90, 90, 60 };

void setup() {
  for (int i = 0; i < 4; i++) {
    servos[i].attach(PIN_SERVO[i]);
    servos[i].write(angulo[i]);
  }
}

void loop() {
  for (int i = 0; i < 4; i++) {
    int v = analogRead(PIN_JOY[i]) - 512;      // -512..511, centro en 0
    if (abs(v) > 60) angulo[i] += v / 256.0;   // zona muerta y movimiento suave
    angulo[i] = constrain(angulo[i], MIN_ANG[i], MAX_ANG[i]);
    servos[i].write((int)angulo[i]);
  }
  delay(15);
}
