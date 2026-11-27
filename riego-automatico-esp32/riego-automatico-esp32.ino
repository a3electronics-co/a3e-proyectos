// Riego automático con ESP32, sensor de suelo capacitivo, relé y mini bomba.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/riego-automatico-esp32
// Sensor de suelo en GPIO34, relé IN en GPIO26 (VCC del relé a VIN).

const int SENSOR = 34, RELE = 26;
const bool RELE_ACTIVO = HIGH;     // si tu relé se activa con LOW, cámbialo a LOW
const int SECO = 3300, MOJADO = 1300;  // calíbralos con el Monitor serie
const int UMBRAL = 35;              // % de humedad para regar
const unsigned long RIEGO_MS = 3000, ESPERA_MS = 60000;

int humedad() {
  int raw = analogRead(SENSOR);
  return constrain(map(raw, SECO, MOJADO, 0, 100), 0, 100);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELE, OUTPUT);
  digitalWrite(RELE, !RELE_ACTIVO);
}

void loop() {
  int h = humedad();
  Serial.printf("Humedad: %d %%\n", h);
  if (h < UMBRAL) {
    Serial.println("Regando...");
    digitalWrite(RELE, RELE_ACTIVO);
    delay(RIEGO_MS);
    digitalWrite(RELE, !RELE_ACTIVO);
    delay(ESPERA_MS);  // deja que el agua baje antes de volver a medir
  }
  delay(5000);
}
