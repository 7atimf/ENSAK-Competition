/* ============================================
   ULTRASONIC SENSOR TEST
   HC-SR04 Distance Measurement
   
   Pin Configuration:
   - TRIG: Digital Pin 8
   - ECHO: Digital Pin 9
   ============================================ */

#include <Arduino.h>

// -------- PIN DEFINITIONS --------
#define TRIG_PIN 8
#define ECHO_PIN 9

// -------- FUNCTION PROTOTYPES --------
void setup();
void loop();
long measureDistance();

// ============================================
void setup()
{
  Serial.begin(9600);
  
  Serial.println("\n================================");
  Serial.println("ULTRASONIC SENSOR TEST");
  Serial.println("HC-SR04 Distance Measurement");
  Serial.println("================================");
  Serial.println("TRIG → Pin 8");
  Serial.println("ECHO → Pin 9");
  Serial.println("================================\n");
  
  // Configure pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  Serial.println("✓ Ultrasonic sensor initialized");
  Serial.println("✓ Starting measurements...\n");
}

// Measure distance using ultrasonic sensor
long measureDistance() {
  // Send 10µs pulse to trigger pin
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // Measure pulse width from echo pin
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // 30ms timeout
  
  // Calculate distance in cm
  // Speed of sound: 340 m/s = 0.034 cm/µs
  // Distance = (duration * 0.034) / 2 (divide by 2 for round trip)
  long distance = duration * 0.034 / 2;
  
  return distance;
}

void loop()
{
  // Measure distance
  long distance = measureDistance();
  
  // Print results
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | ");
  
  // Print distance bar visualization
  Serial.print("█");
  for (int i = 0; i < distance / 2; i++) {
    if (i < 10) Serial.print("█");
    else break;
  }
  Serial.println();
  
  // Add delay for readability
  delay(500);
}

/* ============================================
   HARDWARE CONNECTIONS:
   
   HC-SR04 Ultrasonic Module:
   - VCC → 5V
   - GND → GND
   - TRIG → Arduino Pin 8
   - ECHO → Arduino Pin 9
   
   (Optional) ECHO pin protection:
   - If using with 3.3V microcontroller, use
     voltage divider: ECHO → 10kΩ → 3.3V pin
   
   DISTANCE CALCULATION:
   - Speed of sound: 340 m/s = 0.034 cm/µs
   - Distance = (pulse_duration * 0.034) / 2
   ============================================ */
