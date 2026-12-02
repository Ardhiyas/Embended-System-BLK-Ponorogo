#define BLYNK_TEMPLATE_ID "TMPL6dkLt36o8"
#define BLYNK_TEMPLATE_NAME "SMART FARMING"
#define BLYNK_AUTH_TOKEN "IS8rj2d-QGU0GC8BOo5uUJAQDyhwvt3B"

#include <WiFi.h>
#include <Blynk.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Ruang TIK 2";
char pass[] = "ruang_tik_belakang";

#include <LiquidCrystal_I2C.h>
#include <DHT.h>

BlynkTimer waktu;

#define DHTPIN 4
#define DHTTYPE DHT22

const int pinMQ2 = 34;
const int pinLedHijau = 5;
const int pinLedMerah = 19;
const int pinBuzzer = 18;

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

const float BATAS_GAS_PERSEN = 50.0;
const float BATAS_SUHU = 35.0;
const float BATAS_KELEMBAPAN = 70.0;

String status="";

// Variabel penanda kedip non-blocking (millis)
unsigned long previousMillisBlink = 0;
bool stateKedip = false;

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();
  dht.begin();

  pinMode(pinMQ2, INPUT);
  pinMode(pinLedHijau, OUTPUT);
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("Inisialisasi... ");
  lcd.setCursor(0, 1);
  lcd.print("ESP32 Monitoring");
  delay(1500);
  lcd.clear();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  waktu.setInterval(2000L, hihu);
}

void hihu() {
  unsigned long currentMillis = millis();

  int nilaiAnalogMQ2 = analogRead(pinMQ2);
  float persenGas = (nilaiAnalogMQ2 / 4095.0) * 100.0;

  float kelembapan = dht.readHumidity();
  float suhu = dht.readTemperature();

  if (suhu <= 0) {
    suhu = 0.0;
  }
  if (kelembapan <= 0) {
    kelembapan = 0.0;
  }

  Serial.print("Gas: ");
  Serial.print(persenGas, 1);
  Serial.print("% | ");
  Serial.print("Suhu: ");
  Serial.print(suhu, 1);
  Serial.print(" C | ");
  Serial.print("Kelembapan: ");
  Serial.print(kelembapan, 1);
  Serial.println("%");

  if (persenGas > BATAS_GAS_PERSEN) {
    digitalWrite(pinLedHijau, LOW);
    digitalWrite(pinBuzzer, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Deteksi Gas!    ");
    status="Deteksi Gas!    ";
    lcd.setCursor(0, 1);
    lcd.print("Nilai: ");
    lcd.print(persenGas, 1);
    lcd.print("%     ");

    // Pengganti delay(100) dengan millis
    if (currentMillis - previousMillisBlink >= 100) {
      previousMillisBlink = currentMillis;
      stateKedip = !stateKedip;
      digitalWrite(pinLedMerah, stateKedip);
    }
  }

  else if (persenGas <= BATAS_GAS_PERSEN && (suhu > BATAS_SUHU || kelembapan > BATAS_KELEMBAPAN)) {
    digitalWrite(pinLedHijau, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Suhu/Lem Tinggi!");
    status="Suhu/Lem Tinggi!";
    lcd.setCursor(0, 1);
    lcd.print("S:");
    lcd.print(suhu, 1);
    lcd.print((char)223);
    lcd.print("CL:");
    lcd.print((int)kelembapan);
    lcd.print("%  ");

    // Pengganti delay(500) dengan millis
    if (currentMillis - previousMillisBlink >= 500) {
      previousMillisBlink = currentMillis;
      stateKedip = !stateKedip;
      digitalWrite(pinLedMerah, stateKedip);
      digitalWrite(pinBuzzer, stateKedip);
    }
  }

  else {
    digitalWrite(pinLedHijau, HIGH);
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Kondisi Normal  ");
    status="Kondisi Normal  ";
    lcd.setCursor(0, 1);
    lcd.print("G:");
    lcd.print((int)persenGas);
    lcd.print("% S:");
    lcd.print((int)suhu);
    lcd.print((char)223);
    lcd.print("CL:");
    lcd.print((int)kelembapan);
    lcd.print("% ");
  }

  Blynk.virtualWrite(V0, suhu);
  Blynk.virtualWrite(V1, kelembapan);
  Blynk.virtualWrite(V2, persenGas);
  Blynk.virtualWrite(V3, status);
}

void loop()
{
  Blynk.run();
  waktu.run();
}