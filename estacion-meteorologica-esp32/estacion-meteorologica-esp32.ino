// Estación meteorológica con IA: ESP32, DHT22, BMP280 y OLED. La IA lee la tendencia y pronostica.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/estacion-meteorologica-esp32
// Librerías: "DHT sensor library", "Adafruit BMP280", "Adafruit SSD1306", "Adafruit GFX".
// Conexiones: I2C SDA GPIO21, SCL GPIO22 (BMP280 y OLED). DHT22 datos en GPIO4.

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_SSD1306.h>

const char* PROYECTO = "estacion-meteorologica";
const unsigned long REPORTE_MS = 30UL * 60 * 1000;  // la IA analiza cada 30 minutos (ve las últimas 6 horas)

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
Adafruit_BMP280 bmp;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
unsigned long ultimoReporte = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  dht.begin();
  if (!bmp.begin(0x76) && !bmp.begin(0x77)) Serial.println("BMP280 no encontrado: revisa SDA/SCL");
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED no encontrada");
  oled.setTextColor(SSD1306_WHITE);
  conectarWiFi();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  float p = bmp.readPressure() / 100.0;  // hPa

  if (!ultimoReporte || millis() - ultimoReporte > REPORTE_MS) {
    textoIA = enviarIA("\"temperatura_c\":" + String(t, 1) + ",\"humedad_pct\":" + String(h, 0) + ",\"presion_hpa\":" + String(p, 1), false);
    ultimoReporte = millis();
  }

  oled.clearDisplay();
  oled.setTextSize(2); oled.setCursor(0, 0);
  if (isnan(t)) oled.print("--.- C"); else { oled.print(t, 1); oled.print(" C"); }
  oled.setTextSize(1); oled.setCursor(0, 20);
  oled.printf("%.0f %% HR  %.0f hPa", isnan(h) ? 0 : h, p);
  oled.setCursor(0, 36); oled.print(textoIA);
  oled.display();

  Serial.printf("T=%.1f C  H=%.0f %%  P=%.0f hPa\n", t, h, p);
  delay(30000);  // el DHT22 no debe leerse más de una vez cada 2 s
}
