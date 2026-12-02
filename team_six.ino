#include <SoftwareSerial.h>

SoftwareSerial BT(2, 3);

#define ENA 5
#define ENB 6
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11

int speedValue = 200;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  BT.begin(9600);
  Serial.begin(9600);

  stopCar();
}

void loop() {
  if (BT.available()) {

    char cmd = BT.read();
    Serial.println(cmd);

    switch (cmd) {

      case 'F':
        forward();
        break;

      case 'B':
        backward();
        break;

      case 'L':
        left();
        break;

      case 'R':
        right();
        break;

      case 'S':
        stopCar();
        break;

      case '0': setSpeed(0); break;
      case '1': setSpeed(30); break;
      case '2': setSpeed(60); break;
      case '3': setSpeed(90); break;
      case '4': setSpeed(120); break;
      case '5': setSpeed(150); break;
      case '6': setSpeed(180); break;
      case '7': setSpeed(210); break;
      case '8': setSpeed(235); break;
      case '9': setSpeed(255); break;
    }
  }
}

void setSpeed(int spd) {

  speedValue = spd;
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);
}

void forward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}