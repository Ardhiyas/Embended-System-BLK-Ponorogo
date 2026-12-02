#include <LiquidCrystal_I2C.h>
#include <DHT.h>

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
}

void loop() {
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
    lcd.setCursor(0, 1);
    lcd.print("Nilai: ");
    lcd.print(persenGas, 1);
    lcd.print("%     ");

    digitalWrite(pinLedMerah, HIGH);
    delay(100);
    digitalWrite(pinLedMerah, LOW);
    delay(100);
  }

  else if (persenGas <= BATAS_GAS_PERSEN && (suhu > BATAS_SUHU || kelembapan > BATAS_KELEMBAPAN)) {
    digitalWrite(pinLedHijau, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Suhu/Lem Tinggi!");
    lcd.setCursor(0, 1);
    lcd.print("S:");
    lcd.print(suhu, 1);
    lcd.print((char)223);
    lcd.print("CL:");
    lcd.print((int)kelembapan);
    lcd.print("%  ");


    digitalWrite(pinLedMerah, HIGH);
    digitalWrite(pinBuzzer, HIGH);
    delay(500);

    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);
    delay(500);
  }


  else {
    digitalWrite(pinLedHijau, HIGH);
    digitalWrite(pinLedMerah, LOW);
    digitalWrite(pinBuzzer, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Kondisi Normal  ");
    lcd.setCursor(0, 1);
    lcd.print("G:");
    lcd.print((int)persenGas);
    lcd.print("% S:");
    lcd.print((int)suhu);
    lcd.print((char)223);
    lcd.print("CL:");
    lcd.print((int)kelembapan);
    lcd.print("% ");

    //delay(1000);
  }
}