#include <Servo.h>

// Inisialisasi Objek Servo
Servo servoX;
Servo servoY;

// Definisi Pin Joystik
const int pinVRx = A0; // Sumbu Horizontal
const int pinVRy = A1; // Sumbu Vertikal
const int pinSW  = 2;  // Tombol Select

void setup() {
  // Menghubungkan pin servo
  servoX.attach(9);
  servoY.attach(10);

  // Mengatur pin tombol SEL dengan resistor Pull-Up internal
  pinMode(pinSW, INPUT_PULLUP);

  // Posisi awal kedua servo di tengah (90 derajat)
  servoX.write(90);
  servoY.write(90);
}

void loop() {
  // Membaca nilai analog dari joystik (0 - 1023)
  int valX = analogRead(pinVRx);
  int valY = analogRead(pinVRy);

  // Mengonversi (map) nilai 0-1023 menjadi sudut servo 0-180 derajat
  int sudutX = map(valX, 0, 1023, 0, 180);
  int sudutY = map(valY, 0, 1023, 0, 180);

  // Menggerakkan servo sesuai posisi joystik
  servoX.write(sudutX);
  servoY.write(sudutY);

  // Membaca kondisi tombol SEL (Dipencet = LOW)
  if (digitalRead(pinSW) == LOW) {
    // Fitur tambahan saat tombol joystik ditekan: Reset servo ke posisi tengah
    servoX.write(90);
    servoY.write(90);
    delay(300); // Jeda anti-bounce
  }

  delay(15); // Jeda singkat agar pergerakan servo halus
}