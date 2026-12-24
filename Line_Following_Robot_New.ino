/*
  LINE FOLLOWING ROBOT
  --------------------
  Controller : Arduino UNO
  Sensors    : 2 digital IR line sensors
  Motor driver: L298N
  Motors     : 2 DC geared motors

  Sensor logic used in this sketch:
    LOW  = White surface
    HIGH = Black line

  If your IR sensor module gives the opposite output, change
  BLACK_STATE from HIGH to LOW below.

  L298N connections:
    ENA -> D10
    IN1 -> D9
    IN2 -> D8
    IN3 -> D7
    IN4 -> D6
    ENB -> D5

  IR sensor connections:
    Right sensor OUT -> A0
    Left sensor OUT  -> A1

  Important:
  - Connect Arduino GND and L298N GND together.
  - Power the motors using a suitable external motor battery.
  - Do not power the motors directly from the Arduino 5V pin.
*/

const int RIGHT_SENSOR = A0;
const int LEFT_SENSOR  = A1;

// L298N motor driver pins
const int ENA = 10;  // Left motor speed (PWM)
const int IN1 = 9;
const int IN2 = 8;

const int IN3 = 7;
const int IN4 = 6;
const int ENB = 5;   // Right motor speed (PWM)

// Sensor output representing the black line.
// Change to LOW if your sensor module has inverted output.
const int BLACK_STATE = HIGH;

// Motor speed: PWM range is 0 to 255.
const int BASE_SPEED = 150;
const int TURN_SPEED = 145;

// Set to true if a motor runs in the opposite direction.
const bool LEFT_MOTOR_REVERSED  = false;
const bool RIGHT_MOTOR_REVERSED = false;

void setup() {
  pinMode(RIGHT_SENSOR, INPUT);
  pinMode(LEFT_SENSOR, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopRobot();
  delay(500);
}

void loop() {
  int rightValue = digitalRead(RIGHT_SENSOR);
  int leftValue  = digitalRead(LEFT_SENSOR);

  bool rightOnBlack = (rightValue == BLACK_STATE);
  bool leftOnBlack  = (leftValue == BLACK_STATE);

  // Both sensors see white: move straight.
  if (!leftOnBlack && !rightOnBlack) {
    moveForward(BASE_SPEED, BASE_SPEED);
  }
  // Left sensor sees black: correct towards the left.
  else if (leftOnBlack && !rightOnBlack) {
    turnLeft(TURN_SPEED);
  }
  // Right sensor sees black: correct towards the right.
  else if (!leftOnBlack && rightOnBlack) {
    turnRight(TURN_SPEED);
  }
  // Both sensors see black: stop (intersection or special case).
  else {
    stopRobot();
  }

  delay(10); // Small delay for stable sensor readings.
}

// ---------------- MOTOR CONTROL FUNCTIONS ----------------

void setLeftMotor(int speedValue) {
  speedValue = constrain(speedValue, 0, 255);

  bool forward = true;
  if (LEFT_MOTOR_REVERSED) {
    forward = !forward;
  }

  digitalWrite(IN1, forward ? HIGH : LOW);
  digitalWrite(IN2, forward ? LOW : HIGH);
  analogWrite(ENA, speedValue);
}

void setRightMotor(int speedValue) {
  speedValue = constrain(speedValue, 0, 255);

  bool forward = true;
  if (RIGHT_MOTOR_REVERSED) {
    forward = !forward;
  }

  digitalWrite(IN3, forward ? HIGH : LOW);
  digitalWrite(IN4, forward ? LOW : HIGH);
  analogWrite(ENB, speedValue);
}

void moveForward(int leftSpeed, int rightSpeed) {
  setLeftMotor(leftSpeed);
  setRightMotor(rightSpeed);
}

void turnLeft(int speedValue) {
  // Left motor stops while right motor moves forward.
  analogWrite(ENA, 0);
  setRightMotor(speedValue);
}

void turnRight(int speedValue) {
  // Right motor stops while left motor moves forward.
  setLeftMotor(speedValue);
  analogWrite(ENB, 0);
}

void stopRobot() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
