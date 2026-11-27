// Balanza digital con celda de carga de 5 kg, HX711 y LCD 16x2 I2C en Arduino UNO.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/balanza-digital-arduino
// Librerías: "HX711" (Bogdan Necula) y "LiquidCrystal I2C". HX711: DT D3, SCK D2. LCD: SDA A4, SCL A5.
// Calibración: pon un peso conocido, ajusta FACTOR hasta que la pantalla muestre ese peso.

#include <HX711.h>
#include <LiquidCrystal_I2C.h>

HX711 celda;
LiquidCrystal_I2C lcd(0x27, 16, 2);
float FACTOR = 420.0;  // cambia este valor durante la calibración

void setup() {
  Serial.begin(9600);
  lcd.init(); lcd.backlight();
  lcd.print("Tarando...");
  celda.begin(3, 2);
  celda.set_scale(FACTOR);
  celda.tare();  // la balanza debe estar vacía al encender
  lcd.clear(); lcd.print("Peso:");
}

void loop() {
  float g = celda.get_units(10);
  if (fabs(g) < 1) g = 0;
  lcd.setCursor(0, 1);
  lcd.print(g, 0); lcd.print(" g           ");
  Serial.println(g);
  delay(300);
}
