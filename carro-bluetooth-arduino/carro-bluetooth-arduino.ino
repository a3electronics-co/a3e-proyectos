// Carro robot controlado por Bluetooth (HC-06) con Arduino UNO y L298N.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/carro-bluetooth-arduino
// L298N IN1..IN4: D5, D6, D9, D10. HC-06: TX a D2, RX a D3 con divisor de voltaje (1 kΩ / 2 kΩ).
// Comandos desde la app: F adelante, B atrás, L izquierda, R derecha, S parar. Clave de emparejamiento: 1234.

#include <SoftwareSerial.h>

const int IN1 = 5, IN2 = 6, IN3 = 9, IN4 = 10;
SoftwareSerial bt(2, 3);  // RX, TX del Arduino

void motores(int a1, int a2, int b1, int b2) {
  digitalWrite(IN1, a1); digitalWrite(IN2, a2);
  digitalWrite(IN3, b1); digitalWrite(IN4, b2);
}

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  bt.begin(9600);
  Serial.begin(9600);
}

void loop() {
  if (!bt.available()) return;
  char c = toupper(bt.read());
  Serial.println(c);
  switch (c) {
    case 'F': motores(HIGH, LOW, HIGH, LOW); break;
    case 'B': motores(LOW, HIGH, LOW, HIGH); break;
    case 'L': motores(LOW, HIGH, HIGH, LOW); break;
    case 'R': motores(HIGH, LOW, LOW, HIGH); break;
    case 'S': motores(LOW, LOW, LOW, LOW); break;
  }
}
