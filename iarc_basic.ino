// Ultrasonic Sensor Pins
const int TRIG_PIN = 22;
const int ECHO_PIN = 23;

// IR Sensor Pins (decoder)
const int IR_PINS[] = {34, 35, 36, 39};  

// L298N Motor Driver Pins
const int IN1 = 27, IN2 = 26, IN3 = 12, IN4 = 13;
const int ENA = 14, ENB = 25;  

// Additional IR Sensors (array)
const int S1 = 4, S2 = 5, S3 = 18, S4 = 19, S5 = 21;

// Encoder Pins
const int EncoderPinA1 = 32, EncoderPinB1 = 33;
const int EncoderPinA2 = 2, EncoderPinB2 = 15;

volatile long EncoderValue1 = 0, EncoderValue2 = 0;

// Motor speed constants for line following
const int MAX_SPEED = 255;
const int BASE_SPEED = 150;

void setup() {
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    pinMode(EncoderPinA1, INPUT);
    pinMode(EncoderPinB1, INPUT);
    pinMode(EncoderPinA2, INPUT);
    pinMode(EncoderPinB2, INPUT);

    attachInterrupt(digitalPinToInterrupt(EncoderPinA1), updateEncoder1, RISING);
    attachInterrupt(digitalPinToInterrupt(EncoderPinA2), updateEncoder2, RISING);

    for (int i = 0; i < 4; i++) {
        pinMode(IR_PINS[i], INPUT);
    }
    
    // Setup L298N motor driver pins
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    
    // Setup line follower sensors
    pinMode(S1, INPUT);
    pinMode(S2, INPUT);
    pinMode(S3, INPUT);
    pinMode(S4, INPUT);
    pinMode(S5, INPUT);

    Serial.begin(9600);
}

void loop() {
    // Original sensor readings
    Serial.print("Distance: ");
    Serial.println(getUltrasonicDistance());

    int irData = readIRValues();
    printIRData(irData);
    
    // Line follower logic
    followLine();
    
    delay(100); // Reduced delay for more responsive line following
}

void followLine() {
    // Read IR sensor values (1 for white, 0 for black line)
    int s1Value = digitalRead(S1);
    int s2Value = digitalRead(S2);
    int s3Value = digitalRead(S3);
    int s4Value = digitalRead(S4);
    int s5Value = digitalRead(S5);
    
    // Print sensor values for debugging
    Serial.print("Line Sensors: ");
    Serial.print(s1Value);
    Serial.print(" ");
    Serial.print(s2Value);
    Serial.print(" ");
    Serial.print(s3Value);
    Serial.print(" ");
    Serial.print(s4Value);
    Serial.print(" ");
    Serial.println(s5Value);
    
    // Line following logic
    if (s3Value == 0) {
        // Center sensor detects line - move forward
        moveForward(BASE_SPEED);
    }
    else if (s2Value == 0 || s1Value == 0) {
        // Line is on the left - turn left
        int turnSpeed = s1Value == 0 ? MAX_SPEED : BASE_SPEED;
        turnLeft(turnSpeed);
    }
    else if (s4Value == 0 || s5Value == 0) {
        // Line is on the right - turn right
        int turnSpeed = s5Value == 0 ? MAX_SPEED : BASE_SPEED;
        turnRight(turnSpeed);
    }
    else {
        // No line detected - stop
        stopMotors();
    }
}

void updateEncoder1() {
    EncoderValue1 += (digitalRead(EncoderPinA1) > digitalRead(EncoderPinB1)) ? 1 : -1;
}

void updateEncoder2() {
    EncoderValue2 += (digitalRead(EncoderPinA2) > digitalRead(EncoderPinB2)) ? 1 : -1;
}

float getUltrasonicDistance() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    return (pulseIn(ECHO_PIN, HIGH) * 0.0343) / 2;
}

int readIRValues() {
    int value = 0;
    for (int i = 0; i < 4; i++) {
        value |= digitalRead(IR_PINS[i]) << (3 - i);
    }
    return value;
}

void printIRData(int value) {
    Serial.print("IR Binary: ");
    Serial.print(String(value, BIN));
    Serial.print(" (Decimal: ");
    Serial.print(value);
    Serial.print("), Angle: ");
    Serial.print(value * 10);
    Serial.print(", Speed: ");
    Serial.println(value / 5.0);
}

// Motor control functions for line following
void moveForward(int speed) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
}

void turnLeft(int speed) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);  // Left motor backward
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);   // Right motor forward
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
}

void turnRight(int speed) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);   // Left motor forward
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);  // Right motor backward
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
}

void stopMotors() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
}