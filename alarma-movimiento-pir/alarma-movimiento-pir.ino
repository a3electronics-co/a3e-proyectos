// Alarma de movimiento con sensor PIR HC-SR501, buzzer activo y LED en Arduino UNO.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/alarma-movimiento-pir
// PIR OUT en D2, buzzer en D8, LED en D13 (con 220 Ω).

const int PIR = 2, BUZZER = 8, LED = 13;
const unsigned long DURACION_MS = 5000;

void setup() {
  pinMode(PIR, INPUT); pinMode(BUZZER, OUTPUT); pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println("Calibrando PIR (60 s)...");
  delay(60000);
  Serial.println("Alarma activa");
}

void loop() {
  if (digitalRead(PIR) == HIGH) {
    Serial.println("Movimiento detectado");
    unsigned long inicio = millis();
    while (millis() - inicio < DURACION_MS) {
      digitalWrite(BUZZER, HIGH); digitalWrite(LED, HIGH); delay(150);
      digitalWrite(BUZZER, LOW);  digitalWrite(LED, LOW);  delay(150);
    }
  }
}
