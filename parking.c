#include <Servo.h>

Servo gateServo;

int irEntry = 2;
int irExit = 3;
int servoPin = 9;

int totalSlots = 5;
int cars = 0;

void setup() 
{
  pinMode(irEntry, INPUT);
  pinMode(irExit, INPUT);

  gateServo.attach(9);
  gateServo.write(0);

  Serial.begin(9600);
}

void loop() 
{
  int entrySensor = digitalRead(irEntry);
  int exitSensor = digitalRead(irExit);

  if(entrySensor == LOW && cars < totalSlots)
  {
    Serial.println("Car Entering");

    gateServo.write(90);
    delay(3000);

    gateServo.write(0);
    cars++;

    Serial.print("Cars Parked: ");
    Serial.println(cars);

    delay(1000);
  }

  if(exitSensor == LOW && cars > 0)
  {
    Serial.println("Car Exiting");

    gateServo.write(90);
    delay(3000);

    gateServo.write(0);
    cars--;

    Serial.print("Cars Parked: ");
    Serial.println(cars);

    delay(1000);
  }

  if(cars == totalSlots)
  {
    Serial.println("Parking Full");
  }
}