#include <Servo.h>

// Inisialisasi Objek Servo
Servo myServo;

// Definisi Pin Ultrasonik
const int pinTrig = 6;
const int pinEcho = 7;

// Definisi Pin Servo
const int pinServo = 9;

// Ambang batas jarak (dalam cm) untuk memicu servo
const int jarakBatas = 15; 

void setup() {
  // Set pin ultrasonik
  pinMode(pinTrig, OUTPUT);
  pinMode(pinEcho, INPUT);

  // Set pin servo
  myServo.attach(pinServo);
  
  // Posisi awal servo (0 derajat / tertutup)
  myServo.write(0);

  // Serial Monitor untuk monitoring jarak
  Serial.begin(9600);
}

void loop() {
  // 1. Mengirim sinyal ultrasonik
  digitalWrite(pinTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrig, LOW);

  // 2. Membaca durasi pantulan gelombang (microsecond)
  long durasi = pulseIn(pinEcho, HIGH);

  // 3. Menghitung jarak dalam centimeter (kecepatan suara = 0.034 cm/us)
  int jarak = durasi * 0.034 / 2;

  // Tampilkan jarak ke Serial Monitor
  Serial.print("Jarak: ");
  Serial.print(jarak);
  Serial.println(" cm");

  // 4. Logika Pergerakan Servo berdasarkan Jarak
  if (jarak > 0 && jarak <= jarakBatas) {
    // Jika objek terdeteksi dekat (<= 15 cm)
    myServo.write(90); // Servo bergerak ke 90 derajat (membuka)
    delay(1000);       // Jeda waktu menahan posisi
  } else {
    // Jika tidak ada objek / jauh (> 15 cm)
    myServo.write(0);  // Servo kembali ke 0 derajat (menutup)
  }

  delay(100); // Jeda pembacaan
}