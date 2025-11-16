#define TRIG_PIN 9             // Trigger pin for ultrasonic sensor
#define ECHO_PIN 10            // Echo pin for ultrasonic sensor
#define BUZZER_PIN 8           // Buzzer pin
const int moisturePin = A0;      // Analog pin for the moisture sensor
const int motorPin = 7;          // Digital pin to control the motor
const int moistureThreshold = 400; // Set this based on your sensor's dry reading
unsigned long motorRunTime = 0;  // Track the time the motor has been on
const unsigned long maxRunTime = 300000; // 5 minutes

void setup() {
  Serial.begin(9600);           // Start serial communication
  pinMode(TRIG_PIN, OUTPUT);    // Set trigger pin as output
  pinMode(ECHO_PIN, INPUT);     // Set echo pin as input
  pinMode(BUZZER_PIN, OUTPUT);   // Set buzzer pin as output
  pinMode(moisturePin, INPUT);   // Set moisture pin as input
  pinMode(motorPin, OUTPUT);     // Set motor pin as output
  digitalWrite(motorPin, LOW);   // Ensure motor is initially off
}

void loop() {
  // Ultrasonic sensor code
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2; // Calculate distance in cm

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Activate buzzer if distance is less than 20 cm
  if (distance < 20) {
    tone(BUZZER_PIN, 1000); // Play a tone at 1000 Hz
  } else {
    noTone(BUZZER_PIN); // Turn off the buzzer
  }

  // Moisture sensor code
  int moistureLevel = analogRead(moisturePin); // Read moisture level

  Serial.print("Moisture Level: ");
  Serial.println(moistureLevel);

  if (moistureLevel > moistureThreshold) {
    if (motorRunTime == 0) { // If the motor just started
      motorRunTime = millis(); // Start the timer
    }
    digitalWrite(motorPin, LOW); // Turn OFF the motor
    Serial.println("Motor ON");

    // Check if the motor has been running too long
    if (millis() - motorRunTime >= maxRunTime) {
      digitalWrite(motorPin, HIGH); // Turn ON the motor
      Serial.println("Motor OFF (Timeout)");
      motorRunTime = 0; // Reset the timer
    }
  } else {
    digitalWrite(motorPin, HIGH); // Turn ON the motor
    Serial.println("Motor OFF");
    motorRunTime = 0; // Reset the timer if the moisture is sufficient
  }

  delay(500); // Short delay before the next reading
}
