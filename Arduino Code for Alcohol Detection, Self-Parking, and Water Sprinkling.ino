// Pin Definitions
const int alcoholSensorPin = A0;    // Analog pin for MQ3 alcohol sensor
const int leftRelayPin = 3;         // Relay control pin for Left button on remote
const int forwardRelayPin = 4;      // Relay control pin for Forward button on remote
const int waterMotorControlPin = 6; // Pin to control water motor

// Threshold for Alcohol Detection
int alcoholThreshold = 400; // Adjust this based on sensor calibration

void setup() {
  Serial.begin(9600); // Initialize serial communication
  pinMode(alcoholSensorPin, INPUT);
  pinMode(leftRelayPin, OUTPUT);
  pinMode(forwardRelayPin, OUTPUT);
  pinMode(waterMotorControlPin, OUTPUT);

  // Start with relays and water motor off
  digitalWrite(leftRelayPin, LOW);
  digitalWrite(forwardRelayPin, LOW);
  digitalWrite(waterMotorControlPin, LOW);

  // Initial check to ensure "no alcohol detected" at startup
  while (analogRead(alcoholSensorPin) > alcoholThreshold) {
    Serial.println("Alcohol detected on startup. Waiting until no alcohol is detected...");
    delay(1000); // Wait and check again every second
  }

  Serial.println("No alcohol detected. Car is ready to start.");
}

void loop() {
  int alcoholLevel = analogRead(alcoholSensorPin); // Read alcohol sensor value

  // Display the alcohol level on the Serial Monitor
  Serial.print("Alcohol Level: ");
  Serial.println(alcoholLevel);

  // Check alcohol level
  if (alcoholLevel > alcoholThreshold) {
    Serial.println("Alcohol Detected - Activating left turn and stopping forward movement...");

    // Activate both relays for self-parking
    digitalWrite(leftRelayPin, HIGH);     // Simulate Left button press
    digitalWrite(forwardRelayPin, HIGH);  // Simulate Forward button press
    delay(2000);                          // Keep both buttons "pressed" for 2 seconds

    Serial.println("Self-parking complete. Stopping the car.");
    digitalWrite(leftRelayPin, LOW);      // Turn off Left button relay
    digitalWrite(forwardRelayPin, HIGH);  // Keep Forward button relay on to prevent movement

    // Activate water motor after parking
    Serial.println("Activating water motor...");
    digitalWrite(waterMotorControlPin, HIGH);
    delay(2000); // Run water motor for 2 seconds
    digitalWrite(waterMotorControlPin, LOW);
  }

  delay(100); // Small delay to stabilize readings
}