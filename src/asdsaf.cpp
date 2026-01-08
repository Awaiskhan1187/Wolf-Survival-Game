#include<SoftwareSerial.h> 
byte IN1 = 4; // right motorPWM pin
byte IN2 = 5; // Direction pin
byte IN3 = 6; // left motor 
byte IN4 = 7;
byte tx = 11; //bluetooth transfer data
byte rx = 12; //bluetooth recieve data
byte trigPin = 2;
byte echoPin = 3;
int r_x = 0;
int r_y = 0;
int c_x = 0,c_y = 0;
SoftwareSerial BT(rx,tx);
void setup() { 
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(trigPIN, OUTPUT);
  pinMode(echoPIN, INPUT);
  Serial.begin(9600);
  BT.begin(9600);
  }
  void loop() 
  {
    String value = BT.readStringUntil('\n');
    int values = value.indexOf(','); 
    r_x = value.substring(0, commaIndex).toInt(); 
    r_y = value.substring(commaIndex + 1).toInt(); 
    
    long duration; 
    float distance; 
    
    if(r_x < 0){ 
      analogWrite(IN1, 255); 
      digitalWrite(IN2, LOW); 
      digitalWrite(IN3,LOW); 
      digitalWrite(IN4, LOW); 
      delay(1000); 
      r_x = -r_x;
      digiatlWrite(IN1,LOW);
    }
      while(c_x != r_x){
        duration = pulseIn(echoPin, HIGH, 25000); // timeout for safety 
        distance = duration * 0.034 / 2;
        if(distance >= 0 && distance < 25.4)
        {
          digitalWrite(IN1,LOW);
          digitalWrite(IN3,LOW);
           continue;
        }
          digitalWrite(trigPin, LOW); 
          delayMicroseconds(2); 
          digitalWrite(trigPin, HIGH); 
          delayMicroseconds(10); 
          digitalWrite(trigPin, LOW); 
          analogWrite(IN1, 255); 
          digitalWrite(IN2, LOW); 
          analogWrite(IN3, 255); 
          digitalWrite(IN4, LOW);
          delay(1000);
            c_x += 1; 
        }
          digitalWrite(IN1,LOW); 
          digitalWrite(IN3,LOW); 
          delay(1000); 
          if(r_y < 0)
          { 
            analogWrite(IN3, 255); 
            digitalWrite(IN1, LOW); 
            digitalWrite(IN2, LOW); 
            digitalWrite(IN4, LOW); 
            r_y = -r_y;
         } 
            while(c_y != r_y)
            { 
              duration = pulseIn(echoPin, HIGH, 25000); // timeout for safety 
              distance = duration * 0.034 / 2; 
              if(distance >= 0 && distance < 25.4){ 
                digitalWrite(IN1,LOW); 
                digitalWrite(IN3,LOW); 
                continue; 
                } 
                analogWrite(IN1, 255); 
                digitalWrite(IN2, LOW); 
                analogWrite(IN3,255); 
                digitalWrite(IN4,LOW); 
                delay(1000);
                c_y += 1;
            }
}

