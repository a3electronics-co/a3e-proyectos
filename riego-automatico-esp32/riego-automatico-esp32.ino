// Riego automático con IA: ESP32, sensor de suelo capacitivo, relé y mini bomba.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/riego-automatico-esp32
// Sensor de suelo en GPIO34, relé IN en GPIO26 (VCC del relé a VIN).
// El ESP32 decide cuándo regar. La IA revisa el historial y te avisa si algo anda mal (tanque vacío, fuga, sensor suelto).
// Seguridad local: si riega más de MAX_RIEGOS_HORA veces en una hora, se bloquea y avisa.

const char* PROYECTO = "riego-automatico";
const int SENSOR = 34, RELE = 26;
const bool RELE_ACTIVO = HIGH;          // si tu relé se activa con LOW, cámbialo a LOW
const int SECO = 3300, MOJADO = 1300;   // calíbralos con el Monitor serie
const int UMBRAL = 35;                  // % de humedad para regar
const int MAX_RIEGOS_HORA = 4;
const unsigned long RIEGO_MS = 3000, ESPERA_MS = 60000, REPORTE_MS = 60UL * 60 * 1000;

// ---- Puente de IA (servidor en tu computador o Raspberry Pi: carpeta puente-ia del repositorio) ----
#include <WiFi.h>
#include <HTTPClient.h>
const char* WIFI_RED = "TU_WIFI";
const char* WIFI_CLAVE = "TU_CLAVE";
const char* PUENTE = "http://192.168.1.50:8000/evento";  // IP del computador donde corre el puente
const char* TOKEN = "cambia-este-token";                  // el mismo A3_TOKEN del puente
String textoIA = "";

// Envía las lecturas (pares "nombre":valor en JSON) y devuelve el mensaje corto de la IA para la pantalla.
String enviarIA(const String& lecturas, bool alarma) {
  if (WiFi.status() != WL_CONNECTED) return "Sin Wi-Fi";
  HTTPClient http;
  http.begin(PUENTE);
  http.setTimeout(30000);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-Token", TOKEN);
  int codigo = http.POST(String("{\"proyecto\":\"") + PROYECTO + "\",\"alarma\":" + (alarma ? "true" : "false") +
                         ",\"lecturas\":{" + lecturas + "}}");
  String r = codigo == 200 ? http.getString() : "";
  http.end();
  if (codigo != 200) { Serial.printf("Puente IA: error %d\n", codigo); return "IA sin conexion"; }
  int i = r.indexOf("\"pantalla\":\"");
  if (i < 0) return "";
  i += 12;
  Serial.println("IA: " + r);
  return r.substring(i, r.indexOf('"', i));
}

void conectarWiFi() {
  WiFi.begin(WIFI_RED, WIFI_CLAVE);
  for (int i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) delay(250);
  Serial.println(WiFi.status() == WL_CONNECTED ? "Wi-Fi conectado" : "Sin Wi-Fi: el proyecto sigue funcionando sin IA");
}
// ---------------------------------------------------------------------------------------------------

unsigned long riegos[MAX_RIEGOS_HORA + 1];
int total = 0;
bool bloqueado = false;
unsigned long ultimoReporte = 0;

int humedad() {
  int raw = analogRead(SENSOR);
  return constrain(map(raw, SECO, MOJADO, 0, 100), 0, 100);
}

int riegosUltimaHora() {
  int n = 0;
  for (int i = 0; i < min(total, MAX_RIEGOS_HORA + 1); i++) if (millis() - riegos[i] < 3600000UL) n++;
  return n;
}

void setup() {
  Serial.begin(115200);
  pinMode(RELE, OUTPUT);
  digitalWrite(RELE, !RELE_ACTIVO);
  conectarWiFi();
}

void loop() {
  int h = humedad();
  Serial.printf("Humedad: %d %%\n", h);
  bool rego = false;

  if (h < UMBRAL && !bloqueado) {
    if (riegosUltimaHora() >= MAX_RIEGOS_HORA) {
      bloqueado = true;  // algo no cuadra: deja de regar hasta reiniciar
      Serial.println("Bloqueado: demasiados riegos en una hora");
    } else {
      Serial.println("Regando...");
      digitalWrite(RELE, RELE_ACTIVO);
      delay(RIEGO_MS);
      digitalWrite(RELE, !RELE_ACTIVO);
      riegos[total++ % (MAX_RIEGOS_HORA + 1)] = millis();
      rego = true;
    }
  }

  if (rego || bloqueado || !ultimoReporte || millis() - ultimoReporte > REPORTE_MS) {
    Serial.println(enviarIA("\"suelo_pct\":" + String(h) + ",\"acaba_de_regar\":" + (rego ? "true" : "false") +
                            ",\"riegos_ultima_hora\":" + String(riegosUltimaHora()) + ",\"bloqueado\":" + (bloqueado ? "true" : "false"), bloqueado));
    ultimoReporte = millis();
  }
  delay(rego ? ESPERA_MS : (bloqueado ? REPORTE_MS : 5000));  // tras regar deja que el agua baje antes de medir
}
