#include <Servo.h>  // Include servo.h library

Servo myservo;

int pos = 0;

int motor_speed = 100;  // Set motor speed to maximum (full speed)

boolean fire = false;

#define Left  10   // Left sensor
#define Right 9    // Right sensor
#define Forward 8  // Front sensor

#define LM1 2      // Left motor control pin 1
#define LM2 7      // Left motor control pin 2
#define RM1 4      // Right motor control pin 1
#define RM2 12     // Right motor control pin 2

#define ENA 3      // PWM pin for left motor speed (optional)
#define ENB 5      // PWM pin for right motor speed (optional)

#define pump 6     // Water pump (optional)

void setup() {
  pinMode(Left, INPUT);
  pinMode(Right, INPUT);
  pinMode(Forward, INPUT);

  pinMode(LM1, OUTPUT);
  pinMode(LM2, OUTPUT);
  pinMode(RM1, OUTPUT);
  pinMode(RM2, OUTPUT);

  pinMode(ENA, OUTPUT);  // Enable pin for left motor (optional)
  pinMode(ENB, OUTPUT);  // Enable pin for right motor (optional)

  pinMode(pump, OUTPUT);

  analogWrite(ENA, motor_speed);  // Set maximum motor speed (for left motor)
  analogWrite(ENB, motor_speed);  // Set maximum motor speed (for right motor)

  myservo.attach(11);
  myservo.write(90);  // Center position for servo
}

void put_off_fire() {
  delay(500);  

  // Stop the robot while fighting the fire
  digitalWrite(LM1, HIGH);
  digitalWrite(LM2, HIGH);
  digitalWrite(RM1, HIGH);
  digitalWrite(RM2, HIGH);

  // Activate the pump (optional)
  digitalWrite(pump, HIGH);

  delay(500);  // Simulate fire fighting time
  
  // Sweep the servo motor
  for (pos = 50; pos <= 130; pos += 1) {
    myservo.write(pos);
    delay(10);  
  }

  for (pos = 130; pos >= 50; pos -= 1) {
    myservo.write(pos);
    delay(10);
  }

  // Stop the pump after fire is put off
  digitalWrite(pump, LOW);

  myservo.write(120);  // Reset to a different position (if needed)
  fire = false;  // Fire extinguished
}

// Function to control servo direction based on sensor input
void control_servo_by_sensor() {
  if (digitalRead(Left) == 0) {
    // If the left sensor detects fire, rotate the servo to the left
    myservo.write(150);  // Point the servo to the left
  } 
  else if (digitalRead(Right) == 0) {
    // If the right sensor detects fire, rotate the servo to the right
    myservo.write(45);  // Point the servo to the right
  } 
  else if (digitalRead(Forward) == 0) {
    // If the forward sensor detects fire, keep the servo at the center
    myservo.write(90);  // Center position for forward fire
  }
}

void loop() {
  // Call the new function to adjust the servo based on flame sensor input
  control_servo_by_sensor();

  // If no fire is detected, keep moving forward
  if (digitalRead(Left) == 1 && digitalRead(Right) == 1 && digitalRead(Forward) == 1) {   
    // Move forward
    digitalWrite(LM1, HIGH);
    digitalWrite(LM2, LOW);  // Set motor direction
    digitalWrite(RM1, HIGH);
    digitalWrite(RM2, LOW);  // Set motor direction
  }  
  else if (digitalRead(Forward) == 0) {
    // Fire detected in front, stop and mark fire=true
    digitalWrite(LM1, HIGH);
    digitalWrite(LM2, LOW);
    digitalWrite(RM1, HIGH);
    digitalWrite(RM2, LOW);
    fire = true;
  }   
  else if (digitalRead(Left) == 0) {
    // Fire detected on the left
    digitalWrite(LM1, HIGH);
    digitalWrite(LM2, LOW);  // Turn left
    digitalWrite(RM1, HIGH);
    digitalWrite(RM2, HIGH); // Right motor stays forward
  }
  else if (digitalRead(Right) == 0) {
    // Fire detected on the right
    digitalWrite(LM1, HIGH);
    digitalWrite(LM2, HIGH);  // Left motor stays forward
    digitalWrite(RM1, HIGH);
    digitalWrite(RM2, LOW);   // Turn right
  }

  delay(30);  // Adjust this delay to control movement speed
  
  // If fire is detected, put it off
  while (fire == true) {
    put_off_fire();
  }
}