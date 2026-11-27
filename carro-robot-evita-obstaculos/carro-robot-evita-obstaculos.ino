// Carro robot que evita obstáculos con Arduino UNO, L298N y HC-SR04.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/carro-robot-evita-obstaculos
// Conexiones: IN1..IN4 del L298N a D5, D6, D9, D10. HC-SR04: TRIG D7, ECHO D8.
// Deja puestos los jumpers ENA y ENB del L298N (motores a velocidad máxima).

const int IN1 = 5, IN2 = 6, IN3 = 9, IN4 = 10;
const int TRIG = 7, ECHO = 8;
const int DISTANCIA_MINIMA_CM = 20;

void motores(int a1, int a2, int b1, int b2) {
  digitalWrite(IN1, a1); digitalWrite(IN2, a2);
  digitalWrite(IN3, b1); digitalWrite(IN4, b2);
}
void adelante()  { motores(HIGH, LOW, HIGH, LOW); }
void atras()     { motores(LOW, HIGH, LOW, HIGH); }
void girar()     { motores(HIGH, LOW, LOW, HIGH); }
void detener()   { motores(LOW, LOW, LOW, LOW); }

long distanciaCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);  // 30 ms: unos 5 m
  return us == 0 ? 999 : us / 58;
}

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  Serial.begin(9600);
}

void loop() {
  long d = distanciaCm();
  Serial.println(d);
  if (d < DISTANCIA_MINIMA_CM) {
    detener(); delay(200);
    atras();   delay(400);
    girar();   delay(450);
  } else {
    adelante();
  }
  delay(50);
}
