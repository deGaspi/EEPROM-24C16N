
#include <Wire.h>

//radiacao 1683
void setup(void) {
  Serial.begin(9600);
  Wire.begin();

  for(int i = 0; i < 8; i++){
    byte deviceaddress = 0b1010000 + i;
    for(int j = 0; j < 256; j++){
      writeEEPROM(deviceaddress, j, 0b01010101);
    }
  }
  Serial.println();
  int errSum = 0;
  byte readByte;
  for(int i = 0; i < 8; i++){
    byte deviceaddress = 0b1010000 + i;
    for(int j = 0; j < 256; j++){
      readByte = readEEPROM(deviceaddress, j);
      if(readByte != 85){errSum++;}
      Serial.print(readByte, DEC);
      Serial.print(" | ");
    }
    Serial.println();
  }
  Serial.println(errSum, DEC);

  for(int i = 0; i < 8; i++){
    byte deviceaddress = 0b1010000 + i;
    for(int j = 0; j < 256; j++){
      writeEEPROM(deviceaddress, j, 0b10101010);
    }
  }
  Serial.println();
  int errSum = 0;
  byte readByte;
  for(int i = 0; i < 8; i++){
    byte deviceaddress = 0b1010000 + i;
    for(int j = 0; j < 256; j++){
      readByte = readEEPROM(deviceaddress, j);
      if(readByte != 85){errSum++;}
      Serial.print(readByte, DEC);
      Serial.print(" | ");
    }
    Serial.println();
  }
  Serial.println(errSum, DEC);
}

 
void loop() {}
 
void writeEEPROM(int deviceaddress, byte eeaddress, byte data) {
  Wire.beginTransmission(deviceaddress);
  Wire.write(eeaddress);
  Wire.write(data);
  Wire.endTransmission();
  delay(10);
}
 
byte readEEPROM(int deviceaddress, byte eeaddress) {
  Wire.beginTransmission(deviceaddress);
  Wire.write(eeaddress);
  Wire.endTransmission(false);
 
  Wire.requestFrom(deviceaddress, 1);

  byte rdata;
  if (Wire.available()) rdata = Wire.read();
  return rdata;
}
