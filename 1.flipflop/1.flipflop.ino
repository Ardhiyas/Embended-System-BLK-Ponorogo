#define LEDMerah 2  
#define LEDHijau 3  
#define LEDBiru 4  
#define LEDKuning 5 
#define LEDPutih 6  
#define LEDUngu 7

void setup() {
  pinMode(LEDMerah, OUTPUT);
  pinMode(LEDHijau, OUTPUT);
  pinMode(LEDBiru, OUTPUT);
  pinMode(LEDKuning, OUTPUT);
  pinMode(LEDPutih, OUTPUT);
  pinMode(LEDUngu, OUTPUT);
}

void loop() {
  digitalWrite(LEDMerah, HIGH);
  digitalWrite(LEDHijau, LOW);
  digitalWrite(LEDBiru, LOW);
  digitalWrite(LEDKuning, LOW);
  digitalWrite(LEDPutih, LOW);
  digitalWrite(LEDUngu, LOW);
  delay(200);

  digitalWrite(LEDMerah, LOW);
  digitalWrite(LEDHijau, HIGH);
  digitalWrite(LEDBiru, LOW);
  digitalWrite(LEDKuning, LOW);
  digitalWrite(LEDPutih, LOW);
  digitalWrite(LEDUngu, LOW);
  delay(200);

  digitalWrite(LEDMerah, LOW);
  digitalWrite(LEDHijau, LOW);
  digitalWrite(LEDBiru, HIGH);
  digitalWrite(LEDKuning, LOW);
  digitalWrite(LEDPutih, LOW);
  digitalWrite(LEDUngu, LOW);
  delay(200);

  digitalWrite(LEDMerah, LOW);
  digitalWrite(LEDHijau, LOW);
  digitalWrite(LEDBiru, LOW);
  digitalWrite(LEDKuning, HIGH);
  digitalWrite(LEDPutih, LOW);
  digitalWrite(LEDUngu, LOW);
  delay(200);

  digitalWrite(LEDMerah, LOW);
  digitalWrite(LEDHijau, LOW);
  digitalWrite(LEDBiru, LOW);
  digitalWrite(LEDKuning, LOW);
  digitalWrite(LEDPutih, HIGH);
  digitalWrite(LEDUngu, LOW);
  delay(200);

  digitalWrite(LEDMerah, LOW);
  digitalWrite(LEDHijau, LOW);
  digitalWrite(LEDBiru, LOW);
  digitalWrite(LEDKuning, LOW);
  digitalWrite(LEDPutih, LOW);
  digitalWrite(LEDUngu, HIGH);
  delay(200);
}