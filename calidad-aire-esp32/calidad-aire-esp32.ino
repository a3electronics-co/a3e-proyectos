// Monitor de calidad del aire con ESP32, MQ-135, DHT22 y OLED.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/calidad-aire-esp32
// Librerías: "DHT sensor library", "Adafruit SSD1306", "Adafruit GFX".
// MQ-135 AOUT a GPIO34 con divisor de voltaje (10 kΩ / 20 kΩ). DHT22 en GPIO4. OLED SDA 21 / SCL 22.
// El MQ-135 da un nivel relativo, no ppm calibradas: se compara contra la lectura con aire limpio.

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_SSD1306.h>

DHT dht(4, DHT22);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
int referencia = 0;

int leerMq() {
  long s = 0;
  for (int i = 0; i < 20; i++) { s += analogRead(34); delay(5); }
  return s / 20;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  dht.begin();
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  delay(20000);            // calentamiento mínimo; la primera vez déjalo 24 h
  referencia = leerMq();   // enciéndelo con aire limpio
}

void loop() {
  int nivel = leerMq();
  int pct = referencia ? (nivel - referencia) * 100 / referencia : 0;
  float t = dht.readTemperature(), h = dht.readHumidity();

  oled.clearDisplay();
  oled.setTextSize(1); oled.setCursor(0, 0); oled.print("Aire vs. referencia");
  oled.setTextSize(2); oled.setCursor(0, 14); oled.printf("%+d %%", pct);
  oled.setTextSize(1); oled.setCursor(0, 40); oled.printf("%.1f C  %.0f %% HR", t, h);
  oled.setCursor(0, 54); oled.print(pct > 30 ? "Ventila el lugar!" : "Aire normal");
  oled.display();
  delay(2000);
}
