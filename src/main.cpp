#include <Arduino.h>

constexpr int IN1 = 18;
constexpr int IN2 = 19;
constexpr int IN3 = 21;
constexpr int IN4 = 22;

constexpr int stepsPerRevolution = 2048;

constexpr int rotationSpeed = 2;

void setup()
{
  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);
  Serial.begin(115200);
}

void stepmotor(int step)
{
  switch (step)
  {
  case 0:                     //取0123后面方便i%4计步
    digitalWrite(IN1,LOW);
    digitalWrite(IN2,LOW);
    digitalWrite(IN3,HIGH);
    digitalWrite(IN4,HIGH);
    break;
  case 1:
    digitalWrite(IN1,LOW);
    digitalWrite(IN2,HIGH);
    digitalWrite(IN3,HIGH);
    digitalWrite(IN4,LOW);
    break;
  case 2:
    digitalWrite(IN1,HIGH);
    digitalWrite(IN2,HIGH);
    digitalWrite(IN3,LOW);
    digitalWrite(IN4,LOW);
    break;
  case 3:
    digitalWrite(IN1,HIGH);
    digitalWrite(IN2,LOW);
    digitalWrite(IN3,LOW);
    digitalWrite(IN4,HIGH);
    break;
  default:
    break;
  }
}

void steps_rotate(int steps) 
{
  int direction = steps > 0 ? 1 : -1;     //direction-顺时针与逆时针判断
  steps = abs(steps);

  for (int i = 0; i < steps; i++) {
    int stepIndex;

    if (direction > 0) {
      stepIndex = i % 4;
    } else {
      stepIndex = 3 - (i % 4);
    }

    stepmotor(stepIndex);
    delay(rotationSpeed);
  }
}

void angle_rotate(int degrees)
{
  int steps=(int)(stepsPerRevolution * degrees / 360.0);
  steps_rotate(steps);
}

void loop()
{
  if(Serial.available()>0){
    int degrees=Serial.parseInt();
    angle_rotate(degrees);

    Serial.print("The motor has rotated ");
    Serial.print(degrees);
    Serial.println(" degrees");
  }
}