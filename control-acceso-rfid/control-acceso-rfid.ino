// Control de acceso con RFID RC522, servo SG90 y LCD 16x2 I2C en Arduino UNO.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/control-acceso-rfid
// Librerías: "MFRC522", "Servo", "LiquidCrystal I2C".
// RC522: 3.3V (nunca 5V), RST D9, SDA D10, MOSI D11, MISO D12, SCK D13. Servo D6. LCD SDA A4, SCL A5.
// 1. Carga el programa y abre el Monitor serie a 9600.  2. Acerca tu tarjeta y copia su UID en AUTORIZADOS.

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

MFRC522 rfid(10, 9);
Servo cerrojo;
LiquidCrystal_I2C lcd(0x27, 16, 2);  // prueba 0x3F si la pantalla queda en blanco

const char* AUTORIZADOS[] = { "DE AD BE EF", "12 34 56 78" };

String uidLeido() {
  String s;
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (i) s += ' ';
    if (rfid.uid.uidByte[i] < 0x10) s += '0';
    s += String(rfid.uid.uidByte[i], HEX);
  }
  s.toUpperCase();
  return s;
}

void mensaje(const char* l1, const String& l2) {
  lcd.clear(); lcd.print(l1); lcd.setCursor(0, 1); lcd.print(l2);
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  cerrojo.attach(6);
  cerrojo.write(0);
  lcd.init(); lcd.backlight();
  mensaje("Acerca tu", "tarjeta...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
  String uid = uidLeido();
  Serial.println("UID: " + uid);

  bool ok = false;
  for (const char* a : AUTORIZADOS) if (uid == a) ok = true;

  if (ok) {
    mensaje("Acceso", "permitido");
    cerrojo.write(90);
    delay(3000);
    cerrojo.write(0);
  } else {
    mensaje("Acceso denegado", uid);
    delay(2000);
  }
  rfid.PICC_HaltA();
  mensaje("Acerca tu", "tarjeta...");
}
