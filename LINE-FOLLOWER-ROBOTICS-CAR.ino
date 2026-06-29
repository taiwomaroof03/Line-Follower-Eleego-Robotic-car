#include <AFMotor.h>

// Motors
AF_DCMotor motor1(1, MOTOR12_1KHZ);
AF_DCMotor motor3(3,MOTOR34_1KHZ);

// IR Sensors
#define LEFT_SENSOR A0
#define RIGHT_SENSOR A1

void setup() {
  Serial.begin(9600);

  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  motor1.setSpeed(110);  // start moderate speed
  motor3.setSpeed(110);
}

void loop() {

  int left = digitalRead(LEFT_SENSOR);
  int right = digitalRead(RIGHT_SENSOR);

  // Debug output
  Serial.print("Left: ");
  Serial.print(left);
  Serial.print(" | Right: ");
  Serial.println(right);

  // Line-following logic
  if (left == LOW && right == LOW) {
     // Both off line → stop (line lost)
    motor1.run(FORWARD);
    motor3.run(FORWARD); 
  }
  else if (left == HIGH && right == LOW) {
    // right off → turn right
    motor1.run(FORWARD);
    motor3.run(BACKWARD);
  }
  else if (left == LOW && right == HIGH) {
    // left off → turn left
    motor1.run(BACKWARD);
    motor3.run(FORWARD);
  }
  else {
   // Both on line → go straight
    motor1.run(RELEASE);
    motor3.run(RELEASE);
  }

  delay(50); // small delay for stability
}