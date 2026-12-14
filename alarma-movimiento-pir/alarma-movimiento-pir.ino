// Alarma de movimiento con IA: ESP32, sensor PIR HC-SR501 y buzzer. Te avisa al celular.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/alarma-movimiento-pir
// Placa: ESP32 Dev Module. PIR OUT en GPIO27 (VCC del PIR a VIN, 5 V). Buzzer (S) en GPIO25.
// LED de la placa (GPIO2) = alarma armada. Botón BOOT (GPIO0) arma y desarma.
// La IA recibe cuántas detecciones hubo y a qué hora, y decide si vale la pena avisarte.

const char* PROYECTO = "alarma-pir";
const int PIR = 27, BUZZER = 25, LED = 2, BOTON = 0;
const unsigned long SIRENA_MS = 5000, VENTANA_MS = 10UL * 60 * 1000;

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

bool armada = true;
unsigned long detecciones[20];  // momentos de las últimas detecciones
int total = 0;

int recientes() {
  int n = 0;
  for (int i = 0; i < min(total, 20); i++) if (millis() - detecciones[i] < VENTANA_MS) n++;
  return n;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR, INPUT); pinMode(BUZZER, OUTPUT); pinMode(LED, OUTPUT); pinMode(BOTON, INPUT_PULLUP);
  conectarWiFi();
  Serial.println("Calibrando PIR (60 s)...");
  delay(60000);
  digitalWrite(LED, armada);
  Serial.println("Alarma lista");
}

void loop() {
  if (digitalRead(BOTON) == LOW) {  // arma o desarma
    armada = !armada;
    digitalWrite(LED, armada);
    Serial.println(armada ? "Armada" : "Desarmada");
    enviarIA(String("\"evento\":\"") + (armada ? "armada" : "desarmada") + "\",\"armada\":" + (armada ? "true" : "false"), false);
    while (digitalRead(BOTON) == LOW) delay(10);
  }

  if (digitalRead(PIR) == HIGH) {
    detecciones[total++ % 20] = millis();
    int n = recientes();
    Serial.printf("Movimiento (%d en 10 min)\n", n);
    if (armada) digitalWrite(BUZZER, HIGH);  // sirena local primero
    textoIA = enviarIA("\"detecciones_10min\":" + String(n) + ",\"armada\":" + (armada ? "true" : "false"), armada);
    Serial.println(textoIA);
    if (armada) { delay(SIRENA_MS); digitalWrite(BUZZER, LOW); }
    while (digitalRead(PIR) == HIGH) delay(50);  // espera a que el PIR se libere
  }
  delay(50);
}
