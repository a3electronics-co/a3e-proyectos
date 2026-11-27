// Monitor de plantas con ESP32, sensor de suelo capacitivo, DHT11 y OLED.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/monitor-de-plantas-esp32
// Librerías: "DHT sensor library", "Adafruit SSD1306", "Adafruit GFX".
// Sensor de suelo en GPIO34, DHT11 en GPIO4, OLED SDA GPIO21 / SCL GPIO22.

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_SSD1306.h>

// Calibración: lee el valor en aire seco y dentro de un vaso de agua (Monitor serie) y cámbialos aquí.
const int SECO = 3300, MOJADO = 1300;
const int UMBRAL_RIEGO = 35;  // % por debajo del cual la planta necesita agua

DHT dht(4, DHT11);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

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
}

void loop() {
  int suelo = humedadSuelo();
  float t = dht.readTemperature(), h = dht.readHumidity();

  oled.clearDisplay();
  oled.setTextSize(1); oled.setCursor(0, 0); oled.print("Suelo");
  oled.setTextSize(3); oled.setCursor(0, 12); oled.print(suelo); oled.print("%");
  oled.setTextSize(1); oled.setCursor(0, 42);
  oled.printf("%.0f C  %.0f %% aire", t, h);
  oled.setCursor(0, 54);
  oled.print(suelo < UMBRAL_RIEGO ? "Necesito agua!" : "Todo bien");
  oled.display();
  delay(5000);
}
