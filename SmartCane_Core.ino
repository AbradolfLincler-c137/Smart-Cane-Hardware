/* 
 * Project: Smart Cane - Assistive Haptic Navigation
 * Author: Paras Jadhav
 * Institution: SIT Tumakuru
 * Description: 
 *   Integrates HC-SR04 Ultrasonic sensor (up to 4-meter range) and PIR Motion sensor.
 *   Provides Haptic Pulse Protocol feedback based on proximity.
 */

// --- 1. PIN SETUP ---
const int pirSensorPin = 2;       // Motion Sensor Signal
const int pirPowerPin = 5;        // FAKE 5V for Motion Sensor
const int pirGndPin = 6;          // FAKE GND for Motion Sensor

const int ultrasonicTrigPin = 9;  // Ultrasonic Trigger
const int ultrasonicEchoPin = 10; // Ultrasonic Echo
const int hapticMotorPin = 13;    // Haptic Motor / LED Indicator

// --- 2. VARIABLES ---
long pulseDuration;
int obstacleDistance;
int motionDetectedState = 0;

void setup() {
  Serial.begin(9600); // Start serial communication

  // --- POWER UP THE PIR SENSOR (PHANTOM POWER) ---
  pinMode(pirPowerPin, OUTPUT);
  pinMode(pirGndPin, OUTPUT);
  digitalWrite(pirPowerPin, HIGH); // Turn Pin 5 to 5V (ON)
  digitalWrite(pirGndPin, LOW);    // Turn Pin 6 to 0V (GND)
  
  // --- SENSOR SETUP ---
  pinMode(ultrasonicTrigPin, OUTPUT);
  pinMode(ultrasonicEchoPin, INPUT);
  pinMode(pirSensorPin, INPUT);
  
  // --- MOTOR/ALARM SETUP ---
  pinMode(hapticMotorPin, OUTPUT);

  Serial.println("--- SMART CANE SYSTEM INITIALIZED ---");
  Serial.println("Haptic Navigation Active. (Wait 30s for PIR Calibration)");
  
  // Haptic Boot Sequence: 3 Pulses
  for(int i = 0; i < 3; i++){
    digitalWrite(hapticMotorPin, HIGH); 
    delay(100);
    digitalWrite(hapticMotorPin, LOW); 
    delay(100);
  }
  delay(2000); // Stabilization delay
}

void loop() {
  // --- A. ULTRASONIC CHECK (Distance Measurement up to 4m) ---   
  digitalWrite(ultrasonicTrigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(ultrasonicTrigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(ultrasonicTrigPin, LOW);
  
  pulseDuration = pulseIn(ultrasonicEchoPin, HIGH);
  obstacleDistance = pulseDuration * 0.034 / 2; // Convert to cm
  
  // --- B. PIR CHECK (Motion) ---
  motionDetectedState = digitalRead(pirSensorPin);

  // --- C. HAPTIC PULSE PROTOCOL LOGIC ---
  
  // SITUATION 1: Obstacle is Close (< 50cm)
  if (obstacleDistance < 50 && obstacleDistance > 0) {
    Serial.print("Obstacle Detected! Distance: ");
    Serial.print(obstacleDistance); Serial.println(" cm");
    
    // FAST HAPTIC PULSE (Critical Proximity!)
    digitalWrite(hapticMotorPin, HIGH); 
    delay(50);
    digitalWrite(hapticMotorPin, LOW);  
    delay(50);
  }
  // SITUATION 2: Motion Detected (Person nearby)
  else if (motionDetectedState == HIGH) {
    Serial.println("Motion Detected! (Dynamic Obstacle nearby)");
    
    // SLOW HAPTIC PULSE (Warning)
    digitalWrite(hapticMotorPin, HIGH); 
    delay(500);
    digitalWrite(hapticMotorPin, LOW);  
    delay(200);
  }
  // SITUATION 3: Safe path
  else {
    digitalWrite(hapticMotorPin, LOW);
  }
  
  delay(50); // Loop stability delay
}