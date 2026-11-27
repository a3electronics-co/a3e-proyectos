// Estación meteorológica con ESP32, DHT22, BMP280 y OLED SSD1306.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/estacion-meteorologica-esp32
// Librerías (Gestor de librerías): "DHT sensor library", "Adafruit BMP280", "Adafruit SSD1306", "Adafruit GFX".
// Conexiones: I2C SDA GPIO21, SCL GPIO22 (BMP280 y OLED). DHT22 datos en GPIO4.

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_SSD1306.h>

DHT dht(4, DHT22);
Adafruit_BMP280 bmp;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  dht.begin();
  if (!bmp.begin(0x76) && !bmp.begin(0x77)) Serial.println("BMP280 no encontrado: revisa SDA/SCL");
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED no encontrada");
  oled.setTextColor(SSD1306_WHITE);
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  float p = bmp.readPressure() / 100.0;  // hPa

  oled.clearDisplay();
  oled.setTextSize(1); oled.setCursor(0, 0); oled.print("Estacion A3E");
  oled.setTextSize(2); oled.setCursor(0, 14);
  if (isnan(t)) oled.print("--.- C"); else { oled.print(t, 1); oled.print(" C"); }
  oled.setTextSize(1); oled.setCursor(0, 38);
  oled.print("Humedad: "); oled.print(isnan(h) ? 0 : h, 0); oled.print(" %");
  oled.setCursor(0, 50);
  oled.print("Presion: "); oled.print(p, 0); oled.print(" hPa");
  oled.display();

  Serial.printf("T=%.1f C  H=%.0f %%  P=%.0f hPa\n", t, h, p);
  delay(30000);  // el DHT22 no debe leerse más de una vez cada 2 s
}
