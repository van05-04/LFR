/* usable esp32 pins:
  IR INPUT: 34,35,36VP,39VN // ir sensors
  MOTOR OUTPUT: 27, 26, 12, 24, 14, 25 // all motors
  BOTH used for IR Array: 21,4,5,18,19
  ULTRASONIC: 2,15
  ENCODERS: 32, 33, 22, 23

  LEFT FOR BOTH:(15),32,33, 22, 23
  TX/RX: 16RX,17TX, 1TX, 3RX
  const int IN1 = 27;
  const int IN2 = 26;
  const int IN3 = 12;
  const int IN4 = 13;

  const int ENA = 14;
  const int ENB = 25;

*/

const int IN1 = 27;
const int IN2 = 26;
const int IN3 = 12;
const int IN4 = 13;

const int ENA = 14;  // EnablePin
const int ENB = 25;  

const int S1 = 21;
const int S2 = 4;
const int S3 = 5;
const int S4 = 18;
const int S5 = 19;

int rightmost, right, center, left, leftmost; 
#define Ki 0.0  //integral

int state;
int baseSpeed = 150;
int correction;
int position;
float kp1 = 100;
float kp2 = 180;
float kp3 = 200;
int error;
int leftSpeed;
int rightSpeed;
int lastError = 0;
int integral = 0;
int derivative;
int Kd = 20;

void forward(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
};

void backward(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
};

void turnRight(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
};

void turnLeft(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
};

void stop(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
};

 void motorControl(int leftSpeed , int rightSpeed){
     leftSpeed = constrain(leftSpeed, 0, 255);
     rightSpeed = constrain(rightSpeed, 0, 255);
    
     if (leftSpeed > 0) {
         digitalWrite(IN1, LOW);
         digitalWrite(IN2, HIGH);
     } else {
         digitalWrite(IN1, HIGH);
         digitalWrite(IN2, LOW);
     }

     if (rightSpeed > 0) {
         digitalWrite(IN3, HIGH);
         digitalWrite(IN4, LOW);
     } else {
         digitalWrite(IN3, LOW);
         digitalWrite(IN4, HIGH);  
     }

     analogWrite(ENA, abs(leftSpeed));
     analogWrite(ENB, abs(rightSpeed));

 };
/*
void updateEncoder()
{
  if (digitalRead(EncoderPinA)> digitalRead(EncoderPinB)){
    Encodervalue++;
    }
  else{
    Encodervalue--;
  }
};*/

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  //pinMode(EncoderPinA, INPUT);
  //pinMode(EncoderPinB, INPUT);
  //attachInterrupt(digitalPinToInterrupt(EncoderPinA), updateEncoder, RISING);
}

void loop() {
  // put your main code here, to run repeatedly:

  //analogWrite(ENA, 150);  // speed control
  //analogWrite(ENB, 150);
  //forward();
  //Serial.println(Encodervalue);
  //delay(2000);
  //stop();
  //delay(1000);
  //backward();
  //Serial.println(Encodervalue);
  //delay(2000);

  rightmost = digitalRead(S5);
  right = digitalRead(S4);
  center = digitalRead(S3);
  left = digitalRead(S2);
  leftmost = digitalRead(S1);

  Serial.print("Sensors: ");
  Serial.print(leftmost); Serial.print(" ");
  Serial.print(left); Serial.print(" ");
  Serial.print(center); Serial.print(" ");
  Serial.print(right); Serial.print(" ");
  Serial.println(rightmost);
    
  delay(2);
  
  position = (leftmost * 2 ) + (left * 1) + (center * 0) + (right * -1) + (rightmost * -2);
  error = position;
  integral += error;
  derivative = error - lastError;
  //Serial.println("One loop done");

  if(position == 3 || position == -3){

       correction = (kp2 * error) + (Ki * integral) + (Kd * derivative);  //applying propotional
       leftSpeed = baseSpeed - correction ; 
       rightSpeed = baseSpeed + correction;

     }
     else if (position == -2 || position == 2){
       correction = (kp3 * error) + (Ki * integral)+(Kd * derivative);
       leftSpeed = baseSpeed - correction ; 
       rightSpeed = baseSpeed + correction;
      
     }
    
     else{
       correction = (kp1 * error) + (Ki * integral)+(Kd * derivative);  //applying propotional
       leftSpeed = baseSpeed - correction ; 
       rightSpeed = baseSpeed + correction;

     }
     lastError = error;
     //detect 90 degree turn 
     motorControl(leftSpeed , rightSpeed);
     delay (10);
    
    if (leftmost ==1 && left == 1 && center == 1 && right == 1 && rightmost == 1){
      
       Serial.println("Stopping");
       stop();
       //delay(200);
      
        //digitalWrite(led, HIGH);
        /*digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        analogWrite(ENA, 30);
        analogWrite(ENB,50);*/
      
     }
     else {
       //digitalWrite(led,LOW);
     }

}