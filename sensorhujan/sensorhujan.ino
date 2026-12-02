// Definisi Pin Komponen
const int pinSensorHujan = A0; // Pin Analog Sensor Hujan
const int pinLedMerah   = 4;  // Pin LED Merah
const int pinBuzzer     = 5;  // Pin Buzzer

// Ambang batas pembacaan sensor (0 - 1023)
// Makin basah papan sensor, nilainya makin KECIL.
// Nilai < 700 umumnya menandakan mulai terkena tetesan air/hujan.
const int batasHujan = 700; 

void setup() {
  // Config Pin Output
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);

  // Matikan indikator di awal
  digitalWrite(pinLedMerah, LOW);
  digitalWrite(pinBuzzer, LOW);

  // Inisialisasi Serial Monitor
  Serial.begin(9600);
  Serial.println("Sistem Deteksi Hujan Siap...");
}

void loop() {
  // Membaca nilai analog dari sensor hujan (0 - 1023)
  int nilaiSensor = analogRead(pinSensorHujan);

  // Tampilkan nilai sensor ke Serial Monitor
  Serial.print("Nilai Sensor: ");
  Serial.println(nilaiSensor);

  // Logika saat hujan terdeteksi (Nilai sensor turun di bawah ambang batas)
  if (nilaiSensor < batasHujan) {
    Serial.println(" Status: TERDETEKSI HUJAN!");
    
    // LED dan Buzzer menyala berkedip/alarm
    digitalWrite(pinLedMerah, HIGH);
    digitalWrite(pinBuzzer, HIGH);
    delay(200);
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);
    delay(200);
  } 
  else {
    Serial.println(" Status: Cerah / Kering");
    
    // Matikan LED dan Buzzer
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);
    delay(500);
  }
}