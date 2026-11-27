// Reproductor MP3 con Arduino Nano, DFPlayer Mini, parlante y 3 pulsadores.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/reproductor-mp3-arduino
// Librería: "DFRobotDFPlayerMini". DFPlayer TX a D10, RX a D11 con 1 kΩ en serie. Pulsadores D2, D3, D4 a GND.
// microSD en FAT32 con carpeta "mp3" y archivos 0001.mp3, 0002.mp3...

#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial mp3Serial(10, 11);
DFRobotDFPlayerMini mp3;
const int ANTERIOR = 2, PLAY = 3, SIGUIENTE = 4;
bool sonando = true;

bool presionado(int pin) {
  if (digitalRead(pin) == LOW) { delay(30); while (digitalRead(pin) == LOW) {} return true; }
  return false;
}

void setup() {
  pinMode(ANTERIOR, INPUT_PULLUP); pinMode(PLAY, INPUT_PULLUP); pinMode(SIGUIENTE, INPUT_PULLUP);
  Serial.begin(9600);
  mp3Serial.begin(9600);
  if (!mp3.begin(mp3Serial)) { Serial.println("Revisa la microSD y las conexiones del DFPlayer"); while (true) {} }
  mp3.volume(20);  // 0 a 30
  mp3.play(1);
}

void loop() {
  if (presionado(ANTERIOR)) mp3.previous();
  if (presionado(SIGUIENTE)) mp3.next();
  if (presionado(PLAY)) { sonando ? mp3.pause() : mp3.start(); sonando = !sonando; }
}
