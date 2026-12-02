int pinLed[] = {2, 3, 4, 5, 6, 7, 8};
int jumlahLed = 7; 

byte polaAngka[] = {
  0b00111111, // Angka 0 
  0b00000110, // Angka 1 
  0b01011011, // Angka 2 
  0b01001111, // Angka 3 
  0b01100110, // Angka 4 
  0b01101101, // Angka 5 
  0b01111101, // Angka 6 
  0b00000111, // Angka 7 
  0b01111111, // Angka 8 
  0b01101111  // Angka 9 
};

void setup() {
  for (int i = 0; i < jumlahLed; i++) {
    pinMode(pinLed[i], OUTPUT);
  }
}

void loop() {
  for (int angka = 1; angka <= 9; angka++) {
    for (int i = 0; i < jumlahLed; i++) {
      digitalWrite(pinLed[i], bitRead(polaAngka[angka], i));
    }
    
    delay(1000); // Jeda 1 detik
  }
}