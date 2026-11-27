// Semáforo con LEDs y Arduino UNO.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/semaforo-led-arduino
// LED rojo D10, amarillo D9, verde D8, cada uno con su resistencia de 220 Ω a GND.

const int ROJO = 10, AMARILLO = 9, VERDE = 8;

void luz(int pin, unsigned long ms) {
  digitalWrite(pin, HIGH);
  delay(ms);
  digitalWrite(pin, LOW);
}

void setup() {
  pinMode(ROJO, OUTPUT); pinMode(AMARILLO, OUTPUT); pinMode(VERDE, OUTPUT);
}

void loop() {
  luz(VERDE, 5000);
  for (int i = 0; i < 3; i++) { luz(VERDE, 300); delay(300); }  // verde intermitente
  luz(AMARILLO, 2000);
  luz(ROJO, 5000);
}
