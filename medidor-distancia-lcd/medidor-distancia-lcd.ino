// Medidor de distancia con HC-SR04 y LCD 16x2 I2C en Arduino UNO.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/medidor-distancia-lcd
// Librería: "LiquidCrystal I2C". HC-SR04: TRIG D7, ECHO D8. LCD: SDA A4, SCL A5.

#include <LiquidCrystal_I2C.h>

const int TRIG = 7, ECHO = 8;
LiquidCrystal_I2C lcd(0x27, 16, 2);  // prueba 0x3F si no ves nada

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  lcd.init(); lcd.backlight();
  lcd.print("Distancia:");
}

void loop() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);

  lcd.setCursor(0, 1);
  if (us == 0) lcd.print("Fuera de rango  ");
  else { lcd.print(us / 58.0, 1); lcd.print(" cm          "); }
  delay(200);
}
