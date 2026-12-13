//PROXIMITY SENSOR Embedded C Code

// Define pins for the HC-SR04
const int trigPin = 9;
const int echoPin = 10;

// Define pins for LED and Buzzer
const int ledPin =13;
const int buzzerPin = 4;

// Define distance threshold (in cm)
const int thresholdDistance = 25;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Set pin modes
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Turn off LED and buzzer initially
  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);
}

void loop() {
  // Measure the distance
  long duration = measureDistance();
  int distance = duration / 58; // Convert duration to distance in cm

  // Display distance on the Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Alert if object is within the threshold distance
  if (distance > 0 && distance <= thresholdDistance) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  // Delay for stability
  delay(100);
}

long measureDistance() {
  // Trigger the ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure the echo duration
  return pulseIn(echoPin, HIGH);
}
