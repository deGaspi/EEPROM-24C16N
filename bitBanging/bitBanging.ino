//A0, A1, A2, WP <- GND
//SCL <- digital 2
//SDA <-> digital 4

const int dly = 4;

const int SCL_PIN = 2;
const int SDA_PIN = 4;

void setup() {
  pinMode(SCL_PIN, OUTPUT);  
  pinMode(SDA_PIN, OUTPUT);   
}

bool write0() {
  pinMode(SDA_PIN, OUTPUT);
  //START
  digitalWrite(SCL_PIN, LOW);
  digitalWrite(SDA_PIN, HIGH);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly/2);
  digitalWrite(SDA_PIN, LOW);
  delayMicroseconds(dly/2);

  byte firstAddress = 0b10100000;
  for (int i = 7; i >= 0; i--){
    bool currentBit = bitRead(firstAddress, i);
    digitalWrite(SCL_PIN, LOW);
    digitalWrite(SDA_PIN, currentBit);
    delayMicroseconds(dly);
    digitalWrite(SCL_PIN, HIGH);
    delayMicroseconds(dly);
  }

  //Acknoledgement 1
  digitalWrite(SCL_PIN, LOW);
  pinMode(SDA_PIN, INPUT);    
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);
  
  if(digitalRead(SDA_PIN) != LOW){
    digitalWrite(SCL_PIN, LOW);
    return 1;
  }
  
  //secondAddress
  pinMode(SDA_PIN, OUTPUT);
  byte secondAddress = 0b00000000;
  for (int i = 7; i >= 0; i--){
    bool currentBit = bitRead(secondAddress, i);
    digitalWrite(SCL_PIN, LOW);
    digitalWrite(SDA_PIN, currentBit);
    delayMicroseconds(dly);
    digitalWrite(SCL_PIN, HIGH);
    delayMicroseconds(dly);
  }

  //Acknoledgement 2
  digitalWrite(SCL_PIN, LOW);
  pinMode(SDA_PIN, INPUT);    
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);
  
  if(digitalRead(SDA_PIN) != LOW){
    digitalWrite(SCL_PIN, LOW);
    return 1;
  }

  //write
  pinMode(SDA_PIN, OUTPUT);
  byte data = 0b01010101;
  for (int i = 7; i >= 0; i--){
    bool currentBit = bitRead(data, i);
    digitalWrite(SCL_PIN, LOW);
    digitalWrite(SDA_PIN, currentBit);
    delayMicroseconds(dly);
    digitalWrite(SCL_PIN, HIGH);
    delayMicroseconds(dly);
  }

  //Acknoledgement 3
  digitalWrite(SCL_PIN, LOW);
  pinMode(SDA_PIN, INPUT);    
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);
  
  if(digitalRead(SDA_PIN) != LOW){
    digitalWrite(SCL_PIN, LOW);
    return 1;
  }
  digitalWrite(SCL_PIN, LOW);
  delayMicroseconds(dly);
  
  pinMode(SDA_PIN, OUTPUT);

  //Wait 10ms;
  digitalWrite(SCL_PIN, LOW);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, LOW);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, LOW);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, LOW);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, LOW);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly);

  //STOP
  digitalWrite(SCL_PIN, LOW);
  digitalWrite(SDA_PIN, LOW);
  delayMicroseconds(dly);
  digitalWrite(SCL_PIN, HIGH);
  delayMicroseconds(dly/2);
  digitalWrite(SDA_PIN, HIGH);
  delayMicroseconds(dly/2);

  return 0;
}
