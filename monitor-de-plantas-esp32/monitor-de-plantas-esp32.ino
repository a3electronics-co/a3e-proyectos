// Monitor de plantas con IA: ESP32, sensor de suelo capacitivo, DHT11 y OLED. La IA te dice qué necesita tu planta.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/monitor-de-plantas-esp32
// Librerías: "DHT sensor library", "Adafruit SSD1306", "Adafruit GFX".
// Sensor de suelo en GPIO34, DHT11 en GPIO4, OLED SDA GPIO21 / SCL GPIO22.

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_SSD1306.h>

const char* PROYECTO = "monitor-plantas";
// Calibración: lee el valor en aire seco y dentro de un vaso de agua (Monitor serie) y cámbialos aquí.
const int SECO = 3300, MOJADO = 1300;
const int UMBRAL_RIEGO = 35;  // % por debajo del cual la planta necesita agua
const unsigned long REPORTE_MS = 60UL * 60 * 1000;  // la IA revisa cada hora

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

DHT dht(4, DHT11);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
unsigned long ultimoReporte = 0;

int humedadSuelo() {
  int raw = analogRead(34);
  Serial.printf("Suelo crudo: %d\n", raw);
  return constrain(map(raw, SECO, MOJADO, 0, 100), 0, 100);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  dht.begin();
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  conectarWiFi();
}

void loop() {
  int suelo = humedadSuelo();
  float t = dht.readTemperature(), h = dht.readHumidity();

  if (!ultimoReporte || millis() - ultimoReporte > REPORTE_MS) {
    // Cambia "planta" por la tuya (sabila, orquidea, albahaca...) para consejos a la medida.
    textoIA = enviarIA("\"planta\":\"planta de interior\",\"suelo_pct\":" + String(suelo) + ",\"temperatura_c\":" + String(t, 0) +
                       ",\"humedad_aire_pct\":" + String(h, 0), suelo < UMBRAL_RIEGO);
    ultimoReporte = millis();
  }

  oled.clearDisplay();
  oled.setTextSize(1); oled.setCursor(0, 0); oled.print("Suelo");
  oled.setTextSize(3); oled.setCursor(0, 10); oled.print(suelo); oled.print("%");
  oled.setTextSize(1); oled.setCursor(64, 0); oled.printf("%.0fC %.0f%%", t, h);
  oled.setCursor(0, 40); oled.print(textoIA.length() ? textoIA : (suelo < UMBRAL_RIEGO ? "Necesito agua!" : "Todo bien"));
  oled.display();
  delay(5000);
}
