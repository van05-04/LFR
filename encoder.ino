#define EncoderPinA1 2
#define EncoderPinB1 15
#define ForwardPin1 12
#define BackwardPin1 13
#define EnablePin1 25

#define EncoderPinA2 32
#define EncoderPinB2 33
#define ForwardPin2 27
#define BackwardPin2 26
#define EnablePin2 14

volatile long EncoderValue1 = 0;
volatile long EncoderValue2 = 0;

void setup() {
    pinMode(ForwardPin1, OUTPUT);
    pinMode(BackwardPin1, OUTPUT);
    pinMode(EnablePin1, OUTPUT);
    pinMode(EncoderPinA1, INPUT);
    pinMode(EncoderPinB1, INPUT);

    pinMode(ForwardPin2, OUTPUT);
    pinMode(BackwardPin2, OUTPUT);
    pinMode(EnablePin2, OUTPUT);
    pinMode(EncoderPinA2, INPUT);
    pinMode(EncoderPinB2, INPUT);

    attachInterrupt(digitalPinToInterrupt(EncoderPinA1), updateEncoder1, RISING);
    attachInterrupt(digitalPinToInterrupt(EncoderPinA2), updateEncoder2, RISING);

    Serial.begin(9600);
}

void loop() {
    digitalWrite(ForwardPin1, HIGH);
    digitalWrite(BackwardPin1, LOW);
    analogWrite(EnablePin1, 255);

    digitalWrite(ForwardPin2, HIGH);
    digitalWrite(BackwardPin2, LOW);
    analogWrite(EnablePin2, 255);

    Serial.print("Encoder1: ");
    Serial.print(EncoderValue1);
    Serial.print("  Encoder2: ");
    Serial.println(EncoderValue2);

    delay(100);
}

void updateEncoder1() {
    if (digitalRead(EncoderPinA1) > digitalRead(EncoderPinB1))
        EncoderValue1++;
    else
        EncoderValue1--;
}

void updateEncoder2() {
    if (digitalRead(EncoderPinA2) > digitalRead(EncoderPinB2))
        EncoderValue2++;
    else
        EncoderValue2--;
}