// Asistente de IA por voz con ESP32-S3: hablas, Claude o ChatGPT responde con voz.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/asistente-ia-voz-esp32
//
// Placa (Arduino IDE 2, gestor de placas "esp32" de Espressif 3.x): "ESP32S3 Dev Module",
//   PSRAM: "QSPI PSRAM" (ESP32-S3 SuperMini) u "OPI PSRAM" (placas N16R8), USB CDC On Boot: "Enabled".
// Librerías (Gestor de librerías): "Adafruit GC9A01A" y "Adafruit GFX". ESP_I2S, WiFi y HTTPClient vienen con la placa.
//
// Conexiones (ESP32-S3 SuperMini):
//   INMP441   VDD 3V3, GND GND, L/R GND, SCK GPIO4, WS GPIO5, SD GPIO6
//   MAX98357  VIN 5V,  GND GND, BCLK GPIO7, LRC GPIO8, DIN GPIO9, parlante a + y -
//   GC9A01    VCC 3V3, GND GND, SCL GPIO12, SDA GPIO11, CS GPIO10, DC GPIO3, RST GPIO2, BLK 3V3 (opcional)
//   Botón para hablar: el botón BOOT de la placa (GPIO0). Mantenlo presionado mientras hablas.
//
// El ESP32 no guarda claves de IA: envía el audio al servidor puente (carpeta servidor/), que habla con
// Claude o ChatGPT y devuelve la respuesta ya convertida en voz.

#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP_I2S.h>
#include <SPI.h>
#include <Adafruit_GC9A01A.h>

// ---- Configura esto ----
const char *WIFI_SSID = "TU_WIFI";
const char *WIFI_PASS = "TU_CLAVE";
const char *SERVER_URL = "http://192.168.1.50:8000/talk";  // IP del computador donde corre servidor.py
const char *TOKEN = "cambia-este-token";                  // el mismo A3_TOKEN del servidor
// ------------------------

const int PIN_BTN = 0;
const int MIC_SCK = 4, MIC_WS = 5, MIC_SD = 6;
const int SPK_BCLK = 7, SPK_LRC = 8, SPK_DIN = 9;
const int TFT_SCK = 12, TFT_MOSI = 11, TFT_CS = 10, TFT_DC = 3, TFT_RST = 2;

const uint32_t MIC_RATE = 16000;     // lo que espera el servidor
const uint32_t SPK_RATE = 24000;     // la voz llega en PCM 16 bits a 24 kHz
const uint32_t MAX_SECONDS = 8;
const size_t MAX_BYTES = MIC_RATE * 2 * MAX_SECONDS;

I2SClass mic, spk;
Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);
int16_t *rec;  // audio grabado, en PSRAM

void face(const char *msg, uint16_t color) {
  tft.fillScreen(GC9A01A_BLACK);
  tft.fillCircle(85, 95, 14, color);   // ojos
  tft.fillCircle(155, 95, 14, color);
  tft.fillRoundRect(90, 140, 60, 8, 4, color);  // boca
  tft.setTextColor(GC9A01A_WHITE);
  tft.setTextSize(2);
  int16_t x, y; uint16_t w, h;
  tft.getTextBounds(msg, 0, 0, &x, &y, &w, &h);
  tft.setCursor((240 - w) / 2, 175);
  tft.print(msg);
}

size_t record() {
  static int32_t raw[512];
  size_t n = 0;
  while (digitalRead(PIN_BTN) == LOW && n < MAX_BYTES / 2) {
    size_t got = mic.readBytes((char *)raw, sizeof(raw)) / 4;
    for (size_t i = 0; i < got && n < MAX_BYTES / 2; i++) {
      int32_t s = raw[i] >> 14;  // el INMP441 entrega 24 bits en una palabra de 32; >>14 deja ganancia x4
      rec[n++] = (int16_t)constrain(s, -32768, 32767);
    }
  }
  return n * 2;
}

bool askAndPlay(size_t bytes) {
  HTTPClient http;
  http.setTimeout(60000);
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/octet-stream");
  http.addHeader("X-Token", TOKEN);
  int code = http.POST((uint8_t *)rec, bytes);
  if (code != 200) {
    Serial.printf("Servidor respondió %d\n", code);
    http.end();
    return false;
  }
  face("Hablando...", GC9A01A_GREEN);
  int left = http.getSize();  // el servidor envía Content-Length
  WiFiClient *s = http.getStreamPtr();
  static uint8_t buf[2048];
  while (http.connected() && left != 0) {
    size_t avail = s->available();
    if (!avail) { delay(1); continue; }
    int n = s->readBytes(buf, min(avail, sizeof(buf)));
    spk.write(buf, n);
    if (left > 0) left -= n;
  }
  memset(buf, 0, sizeof(buf));
  spk.write(buf, sizeof(buf));  // silencio al final para que no quede un chasquido
  http.end();
  return true;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BTN, INPUT_PULLUP);

  SPI.begin(TFT_SCK, -1, TFT_MOSI, TFT_CS);
  tft.begin();
  face("Conectando...", GC9A01A_BLUE);

  rec = (int16_t *)ps_malloc(MAX_BYTES);
  if (!rec) {
    face("Sin PSRAM", GC9A01A_RED);
    Serial.println("Activa la PSRAM en Herramientas > PSRAM");
    while (true) delay(1000);
  }

  mic.setPins(MIC_SCK, MIC_WS, -1, MIC_SD);
  if (!mic.begin(I2S_MODE_STD, MIC_RATE, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) Serial.println("Error iniciando el micrófono");
  spk.setPins(SPK_BCLK, SPK_LRC, SPK_DIN);
  if (!spk.begin(I2S_MODE_STD, SPK_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO)) Serial.println("Error iniciando el amplificador");

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(300);
  Serial.printf("Wi-Fi OK, IP %s\n", WiFi.localIP().toString().c_str());
  face("Manten BOOT", GC9A01A_CYAN);
}

void loop() {
  if (digitalRead(PIN_BTN) != LOW) { delay(10); return; }
  face("Escuchando...", GC9A01A_YELLOW);
  size_t bytes = record();
  if (bytes < MIC_RATE / 2) { face("Manten BOOT", GC9A01A_CYAN); return; }  // menos de 0,25 s: ignorar
  face("Pensando...", GC9A01A_MAGENTA);
  if (!askAndPlay(bytes)) { face("Error servidor", GC9A01A_RED); delay(1500); }
  face("Manten BOOT", GC9A01A_CYAN);
}
