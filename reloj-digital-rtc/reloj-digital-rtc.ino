// Reloj digital con Arduino Nano, RTC DS3231 y display TM1637.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/reloj-digital-rtc
// Librerías: "RTClib" (Adafruit) y "TM1637" (Avishay Orpaz).
// DS3231: SDA A4, SCL A5. TM1637: CLK D2, DIO D3.

#include <RTClib.h>
#include <TM1637Display.h>

RTC_DS3231 rtc;
TM1637Display display(2, 3);

void setup() {
  Serial.begin(9600);
  display.setBrightness(4);
  if (!rtc.begin()) Serial.println("DS3231 no encontrado");
  // Ajusta la hora una sola vez: descomenta, carga, vuelve a comentar y carga de nuevo.
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  DateTime now = rtc.now();
  bool puntos = now.second() % 2 == 0;
  display.showNumberDecEx(now.hour() * 100 + now.minute(), puntos ? 0b01000000 : 0, true);
  delay(250);
}
