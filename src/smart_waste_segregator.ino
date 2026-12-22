#include <Servo.h>

// Pin Definitions
const int trigPin = 9;          // Ultrasonic sensor Trigger pin
const int echoPin = 10;         // Ultrasonic sensor Echo pin
const int irPin = 2;            // IR sensor (detects waste on plate)
const int metalPin = 3;         // Inductive proximity sensor (detects metal)
const int moisturePin = A0;     // Soil moisture / Raindrop sensor (detects wet waste)

const int servoLidPin = 5;      // Servo to open/close or tilt the waste plate
const int servoBasePin = 6;     // Servo to rotate the bin/chute

// Thresholds
const int MOISTURE_THRESHOLD = 600; // Lower value = wetter (adjust based on calibration)
const int BIN_FULL_DISTANCE = 10;   // Distance in cm to consider a bin full

// Servo Angles
const int BASE_DRY_ANGLE = 0;
const int BASE_WET_ANGLE = 90;
const int BASE_METAL_ANGLE = 180;
const int LID_CLOSED_ANGLE = 0;
const int LID_OPEN_ANGLE = 120;

Servo servoLid;
Servo servoBase;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(irPin, INPUT);
  pinMode(metalPin, INPUT);
  pinMode(moisturePin, INPUT);

  servoLid.attach(servoLidPin);
  servoBase.attach(servoBasePin);

  // Initialize to default resting positions
  servoBase.write(BASE_DRY_ANGLE);
  servoLid.write(LID_CLOSED_ANGLE);
  
  Serial.println("Smart Waste Segregator Initialized...");
  delay(1000);
}

void loop() {
  // IR sensor outputs LOW when an object is detected (common for standard IR modules)
  if (digitalRead(irPin) == LOW) {
    Serial.println("Waste detected! Analyzing...");
    delay(1500); // Allow waste to settle on the sensor plate

    int metalState = digitalRead(metalPin);
    int moistureValue = analogRead(moisturePin);

    Serial.print("Metal Sensor: ");
    Serial.print(metalState == HIGH ? "DETECTED" : "NONE");
    Serial.print(" | Moisture Value: ");
    Serial.println(moistureValue);

    // 1. Check for Metal (Note: depending on NPN/PNP sensor, adjust HIGH/LOW)
    if (metalState == LOW) {
      Serial.println("Classification: METAL WASTE");
      sortWaste(BASE_METAL_ANGLE);
    }
    // 2. Check for Wet Waste
    else if (moistureValue < MOISTURE_THRESHOLD) {
      Serial.println("Classification: WET WASTE");
      sortWaste(BASE_WET_ANGLE);
    }
    // 3. Default to Dry Waste
    else {
      Serial.println("Classification: DRY WASTE");
      sortWaste(BASE_DRY_ANGLE);
    }

    // Check bin level after dropping
    checkBinLevel();
    delay(2000); // Cooldown before next cycle
  }
}

void sortWaste(int targetAngle) {
  // Rotate base chute to target compartment
  servoBase.write(targetAngle);
  delay(1000);

  // Tilt plate / open lid to drop waste
  servoLid.write(LID_OPEN_ANGLE);
  delay(1500);

  // Return lid to closed position
  servoLid.write(LID_CLOSED_ANGLE);
  delay(1000);

  // Return base to default position
  servoBase.write(BASE_DRY_ANGLE);
}

void checkBinLevel() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  Serial.print("Bin fill distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= BIN_FULL_DISTANCE) {
    Serial.println("ALERT: Bin is full!");
  }
}
