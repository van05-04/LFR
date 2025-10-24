const int IR1 = 34;
const int IR2 = 35;
const int IR3 = 36;
const int IR4 = 39;

void setup() {
  // Start serial communication at 9600 baud rate
  Serial.begin(9600);

  // Set IR sensor pins as input
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);
  pinMode(IR4, INPUT);
}

void loop() {
  // Read the values from the input pins
  int IR2_value = digitalRead(IR2);
  int IR1_value = digitalRead(IR1);
  int IR4_value = digitalRead(IR4);
  int IR3_value = digitalRead(IR3);

  // Combine the values in the order IR2, IR1, IR4, IR3 into a 4-bit binary number
  int combinedBinary = (IR2_value << 3) | (IR1_value << 2) | (IR4_value << 1) | IR3_value;

  // Print the combined 4-bit binary number
  Serial.print("The combined 4-bit binary value is: ");

  // Force the print to display 4 bits using bitset
  String binaryString = String(combinedBinary, BIN);  // Convert to binary string
  while (binaryString.length() < 4) {
    binaryString = "0" + binaryString;  // Pad with leading zeros if needed
  }
  Serial.print(binaryString);  // Print the padded binary number

  // Print the decimal value as well
  Serial.print(" (Binary), ");
  Serial.print(combinedBinary, DEC);  // Print in decimal format
  Serial.print(" (Decimal), ");

  // Calculate and print the angle (decimal * 10)
  int angle = combinedBinary * 10;
  Serial.print("Angle: ");
  Serial.print(angle);  // Print angle

  // Calculate and print the speed (decimal / 5)
  float speed = combinedBinary / 5.0;
  Serial.print(", Speed: ");
  Serial.println(speed);  // Print speed

  // Wait for 1 second before reading again
  delay(1000);
}