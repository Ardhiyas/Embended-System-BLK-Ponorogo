int lampu;
int pot;


void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
pinMode(A0, INPUT);
pinMode(3, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  pot = analogRead(A0);
  lampu=map(pot,0,1023,0,255);
  analogWrite(3,lampu);
  Serial.println(pot);
}
