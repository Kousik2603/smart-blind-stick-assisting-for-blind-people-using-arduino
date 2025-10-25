// --- Pin Definitions ---

// Output Pins for Alerts
const int buzzerPin = 13;
const int vibrationPin = 4;

// Front Sensor Pins
const int trigFront = 9;
const int echoFront = 10;

// Left Sensor Pins
const int trigLeft = 7;
const int echoLeft = 8;

// Right Sensor Pins
const int trigRight = 5;
const int echoRight = 6;


void setup() {
  // Start serial communication for debugging purposes
  Serial.begin(9600);

  // Set the pin modes for output devices
  pinMode(vibrationPin, OUTPUT);
  // Note: pinMode for buzzer is handled by the tone() function

  // Set the pin modes for all three ultrasonic sensors
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);
}

void loop() {
  // Step 1: Read the distance from all three sensors
  int distanceFront = getDistanceCm(trigFront, echoFront);
  int distanceLeft = getDistanceCm(trigLeft, echoLeft);
  int distanceRight = getDistanceCm(trigRight, echoRight);

  // Step 2: Find the minimum of the three distances
  int minDistance = min(distanceFront, min(distanceLeft, distanceRight));

  // Print the values to the Serial Monitor to see what's happening
  Serial.print("Front: ");
  Serial.print(distanceFront);
  Serial.print(" cm, Left: ");
  Serial.print(distanceLeft);
  Serial.print(" cm, Right: ");
  Serial.print(distanceRight);
  Serial.print(" cm  >> Closest: ");
  Serial.print(minDistance);
  Serial.println(" cm");


  // Step 3: Apply the conditions based on the closest detected object
  if (minDistance < 25) {
    // Condition: Object is very close (< 25cm)
    // Action: Turn ON both buzzer and vibration motor
    tone(buzzerPin, 800); // A high-frequency tone for urgent alert
    digitalWrite(vibrationPin, HIGH);

  } else if (minDistance < 35) {
    // Condition: Object is near (25cm to 35cm)
    // Action: Turn ON buzzer only
    tone(buzzerPin, 500); // A lower frequency tone for warning
    digitalWrite(vibrationPin, LOW);

  } else {
    // Condition: No objects are closer than 35cm
    // Action: Turn OFF both buzzer and vibration motor
    noTone(buzzerPin);
    digitalWrite(vibrationPin, LOW);
  }

  // A short delay before the next cycle of readings
  delay(100);
}

/**
 * @brief Measures distance in centimeters using a specified ultrasonic sensor.
 * @param trigPin The trigger pin of the sensor.
 * @param echoPin The echo pin of the sensor.
 * @return The calculated distance in cm.
 */
int getDistanceCm(int trigPin, int echoPin) {
  // Ensure the trigger pin is low initially
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Send a 10-microsecond high pulse to trigger the sensor
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the duration of the echo pulse (in microseconds)
  long duration = pulseIn(echoPin, HIGH);

  // Calculate the distance: (duration * speed of sound) / 2
  // Speed of sound is approx. 0.034 cm/microsecond
  int distance = duration * 0.034 / 2;

  return distance;
}