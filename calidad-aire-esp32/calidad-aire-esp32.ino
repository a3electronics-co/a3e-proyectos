// Detector de gases con alarma e IA: ESP32, MQ-2, MQ-135, DHT22, OLED y buzzer.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/calidad-aire-esp32
// Librerías: "DHT sensor library", "Adafruit SSD1306", "Adafruit GFX". Placa: ESP32 Dev Module.
// MQ-2 AOUT a GPIO35 y MQ-135 AOUT a GPIO34, cada uno con divisor 10 kΩ / 20 kΩ. DHT22 en GPIO4.
// Buzzer (S) en GPIO25. OLED SDA 21 / SCL 22.
// La alarma suena localmente al instante, con o sin Wi-Fi. La IA interpreta las lecturas y te avisa al celular.
// Los MQ dan un nivel relativo, no ppm calibradas: se comparan contra la lectura con aire limpio.
// Este proyecto es educativo: no reemplaza un detector de gas certificado.

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_SSD1306.h>

const char* PROYECTO = "detector-gases";
const int MQ2 = 35, MQ135 = 34, BUZZER = 25;
const int ALARMA_PCT = 50;                       // % sobre la referencia del MQ-2 que dispara la alarma
const unsigned long REPORTE_MS = 10UL * 60 * 1000;  // reporte normal a la IA cada 10 minutos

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

DHT dht(4, DHT22);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
int ref2 = 0, ref135 = 0;
bool alarmaAnterior = false;
unsigned long ultimoReporte = 0;

int leer(int pin) {
  long s = 0;
  for (int i = 0; i < 20; i++) { s += analogRead(pin); delay(5); }
  return s / 20;
}
int pct(int nivel, int ref) { return ref ? (nivel - ref) * 100 / ref : 0; }

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);
  Wire.begin(21, 22);
  dht.begin();
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  oled.clearDisplay(); oled.setCursor(0, 0); oled.print("Calentando sensores..."); oled.display();
  conectarWiFi();
  delay(60000);            // calentamiento mínimo; la primera vez déjalos 24 h encendidos
  ref2 = leer(MQ2);        // enciéndelo con aire limpio
  ref135 = leer(MQ135);
}

void loop() {
  int gas = pct(leer(MQ2), ref2), aire = pct(leer(MQ135), ref135);
  float t = dht.readTemperature(), h = dht.readHumidity();
  bool alarma = gas > ALARMA_PCT;
  digitalWrite(BUZZER, alarma);  // primero la alarma local, sin esperar a la IA

  if (alarma != alarmaAnterior || millis() - ultimoReporte > REPORTE_MS || !ultimoReporte) {
    textoIA = enviarIA("\"gas_mq2_pct\":" + String(gas) + ",\"aire_mq135_pct\":" + String(aire) +
                       ",\"temperatura_c\":" + String(t, 1) + ",\"humedad_pct\":" + String(h, 0), alarma);
    ultimoReporte = millis();
    alarmaAnterior = alarma;
  }

  oled.clearDisplay();
  oled.setTextSize(1); oled.setCursor(0, 0); oled.printf("Gas %+d%%  Aire %+d%%", gas, aire);
  oled.setTextSize(2); oled.setCursor(0, 12); oled.print(alarma ? "ALARMA!" : "Normal");
  oled.setTextSize(1); oled.setCursor(0, 32); oled.printf("%.1f C  %.0f %% HR", t, h);
  oled.setCursor(0, 44); oled.print(textoIA);
  oled.display();
  delay(2000);
}
