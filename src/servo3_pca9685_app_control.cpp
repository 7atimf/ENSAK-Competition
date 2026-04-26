/* ============================================
   3 SERVO MOTORS - APP CONTROL VERSION
   PCA9685 PWM Driver
   Servo Pins: 0, 2, 4 (on PCA9685)
   
   COMMANDS (via Serial):
   - MOVE Servo Angle Duration  (e.g., "MOVE 0 110 2000")
   - START                       (start sequence)
   - STOP                        (stop sequence)
   - STATUS                      (show current positions)
   - HELP                        (show all commands)
   - STEP1, STEP2, ... STEP5     (run specific step)
   ============================================ */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// -------- PCA9685 SERVO DRIVER --------
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// -------- PWM VALUES FOR SERVO --------
#define SERVOMIN 150    // 0 degrees
#define SERVOMAX 600    // 180 degrees

// -------- SERVO POSITIONS (5 Steps) --------
#define S0_POS1 110
#define S0_POS2 110
#define S0_POS3 110
#define S0_POS4 180
#define S0_POS5 110

#define S2_POS1 90
#define S2_POS2 40
#define S2_POS3 90
#define S2_POS4 50
#define S2_POS5 90

#define S4_POS1 90
#define S4_POS2 130
#define S4_POS3 90
#define S4_POS4 130
#define S4_POS5 90

// -------- CONTROL VARIABLES --------
bool isRunning = false;
int currentS0 = 90;
int currentS2 = 90;
int currentS4 = 90;

// -------- FUNCTION PROTOTYPES --------
void setup();
void loop();
void printWelcome();
void printPrompt();
int angleToMicros(int angle);
void moveServoSmooth(int pin, int from, int to, unsigned long durationMS);
void printHelp();
void printStatus();
void processCommand();
void runStep1();
void runStep2();
void runStep3();
void runStep4();
void runStep5();

// ============================================
void setup()
{
  Serial.begin(9600);
  printWelcome();
  
  Wire.begin();
  pwm.begin();
  pwm.setPWMFreq(50);
  delay(10);
  
  // Set all servos to center position (90°)
  pwm.setPWM(0, 0, angleToMicros(90));
  pwm.setPWM(2, 0, angleToMicros(90));
  pwm.setPWM(4, 0, angleToMicros(90));
  delay(500);
  
  Serial.println("✓ PCA9685 initialized");
  Serial.println("✓ All servos set to 90°");
  Serial.println("\nType HELP for commands\n");
  printPrompt();
}

void printWelcome() {
  Serial.println("\n================================");
  Serial.println("3 SERVO APP CONTROL");
  Serial.println("PCA9685 PWM Driver");
  Serial.println("================================");
  Serial.println("Servo 0 (S0) → Pin 0");
  Serial.println("Servo 2 (S2) → Pin 2");
  Serial.println("Servo 4 (S4) → Pin 4");
  Serial.println("================================\n");
}

void printPrompt() {
  Serial.print("> ");
}

// Maps an angle (0-180°) to a PWM value
int angleToMicros(int angle) {
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// Moves a servo smoothly over a specified duration
void moveServoSmooth(int pin, int from, int to, unsigned long durationMS) {
  unsigned long startTime = millis();
  
  while ((millis() - startTime < durationMS) && isRunning) {
    long elapsed = millis() - startTime;
    float progress = (float)elapsed / durationMS;
    
    int currentAngle;
    if (to > from) {
      currentAngle = from + (int)(progress * (to - from));
    } else {
      currentAngle = from - (int)(progress * (from - to));
    }
    
    pwm.setPWM(pin, 0, angleToMicros(currentAngle));
    delay(15);
    
    // Check for commands during movement
    if (Serial.available()) {
      processCommand();
      if (!isRunning) return;
    }
  }
  
  // Ensure we reach exact target
  pwm.setPWM(pin, 0, angleToMicros(to));
  
  // Update current position
  if (pin == 0) currentS0 = to;
  else if (pin == 2) currentS2 = to;
  else if (pin == 4) currentS4 = to;
}

// Display help
void printHelp() {
  Serial.println("\n╔══════════════════════════════════════════╗");
  Serial.println("║         AVAILABLE COMMANDS              ║");
  Serial.println("╠══════════════════════════════════════════╣");
  Serial.println("║ MOVE <servo> <angle> <duration>         ║");
  Serial.println("║ Example: MOVE 0 110 2000                ║");
  Serial.println("║                                          ║");
  Serial.println("║ START          - Start auto sequence     ║");
  Serial.println("║ STOP           - Stop auto sequence      ║");
  Serial.println("║ STATUS         - Show current angles     ║");
  Serial.println("║ STEP1 to STEP5 - Run specific step       ║");
  Serial.println("║ HELP           - Show this message       ║");
  Serial.println("╚══════════════════════════════════════════╝\n");
}

// Display current status
void printStatus() {
  Serial.println("\n┌─ CURRENT STATUS ─┐");
  Serial.print("S0 → ");
  Serial.print(currentS0);
  Serial.println("°");
  Serial.print("S2 → ");
  Serial.print(currentS2);
  Serial.println("°");
  Serial.print("S4 → ");
  Serial.print(currentS4);
  Serial.println("°");
  Serial.print("Mode: ");
  Serial.println(isRunning ? "RUNNING SEQUENCE" : "MANUAL CONTROL");
  Serial.println("└──────────────────┘\n");
}

// Process serial commands
void processCommand() {
  if (!Serial.available()) return;
  
  String command = Serial.readStringUntil('\n');
  command.toUpperCase();
  command.trim();
  
  if (command == "") return;
  
  // Echo command
  Serial.print("< ");
  Serial.println(command);
  
  if (command == "HELP") {
    printHelp();
  }
  
  else if (command == "STATUS") {
    printStatus();
  }
  
  else if (command.startsWith("MOVE")) {
    // MOVE <servo> <angle> <duration>
    int servo = -1;
    int angle = -1;
    unsigned long duration = 2000;
    
    if (sscanf(command.c_str(), "MOVE %d %d %lu", &servo, &angle, &duration) >= 2) {
      if (servo >= 0 && servo <= 4 && angle >= 0 && angle <= 180) {
        moveServoSmooth(servo, 
                       (servo == 0 ? currentS0 : (servo == 2 ? currentS2 : currentS4)), 
                       angle, 
                       duration);
        Serial.println("✓ Movement complete");
      } else {
        Serial.println("✗ Invalid servo (0,2,4) or angle (0-180)");
      }
    } else {
      Serial.println("✗ Format: MOVE <servo> <angle> [duration]");
    }
  }
  
  else if (command == "START") {
    Serial.println("▶ Starting auto sequence...\n");
    isRunning = true;
  }
  
  else if (command == "STOP") {
    Serial.println("⏸ Sequence stopped\n");
    isRunning = false;
  }
  
  else if (command == "STEP1") {
    runStep1();
  }
  else if (command == "STEP2") {
    runStep2();
  }
  else if (command == "STEP3") {
    runStep3();
  }
  else if (command == "STEP4") {
    runStep4();
  }
  else if (command == "STEP5") {
    runStep5();
  }
  
  else {
    Serial.println("✗ Unknown command. Type HELP for list");
  }
  
  printPrompt();
}

// Predefined step functions
void runStep1() {
  Serial.println("\n┌─ STEP 1 ─┐");
  Serial.println("S0=110° | S2=90° | S4=90°\n");
  
  Serial.println("▶ S0 moving...");
  moveServoSmooth(0, currentS0, S0_POS1, 3000);
  
  Serial.println("▶ S2 moving...");
  moveServoSmooth(2, currentS2, S2_POS1, 3000);
  
  Serial.println("▶ S4 moving...");
  moveServoSmooth(4, currentS4, S4_POS1, 3000);
  
  Serial.println("✓ Step 1 complete\n");
}

void runStep2() {
  Serial.println("\n┌─ STEP 2 ─┐");
  Serial.println("S0=110° | S2=40° | S4=130°\n");
  
  Serial.println("▶ S0 moving...");
  moveServoSmooth(0, currentS0, S0_POS2, 3000);
  
  Serial.println("▶ S2 moving...");
  moveServoSmooth(2, currentS2, S2_POS2, 3000);
  
  Serial.println("▶ S4 moving...");
  moveServoSmooth(4, currentS4, S4_POS2, 3000);
  
  Serial.println("✓ Step 2 complete\n");
}

void runStep3() {
  Serial.println("\n┌─ STEP 3 ─┐");
  Serial.println("S0=110° | S2=90° | S4=90°\n");
  
  Serial.println("▶ S0 moving...");
  moveServoSmooth(0, currentS0, S0_POS3, 3000);
  
  Serial.println("▶ S2 moving...");
  moveServoSmooth(2, currentS2, S2_POS3, 3000);
  
  Serial.println("▶ S4 moving...");
  moveServoSmooth(4, currentS4, S4_POS3, 3000);
  
  Serial.println("✓ Step 3 complete\n");
}

void runStep4() {
  Serial.println("\n┌─ STEP 4 ─┐");
  Serial.println("S0=180° | S2=50° | S4=130°\n");
  
  Serial.println("▶ S0 moving...");
  moveServoSmooth(0, currentS0, S0_POS4, 3000);
  
  Serial.println("▶ S2 moving...");
  moveServoSmooth(2, currentS2, S2_POS4, 3000);
  
  Serial.println("▶ S4 moving...");
  moveServoSmooth(4, currentS4, S4_POS4, 3000);
  
  Serial.println("✓ Step 4 complete\n");
}

void runStep5() {
  Serial.println("\n┌─ STEP 5 (REVERSE ORDER) ─┐");
  Serial.println("S0=110° | S2=90° | S4=90°\n");
  
  Serial.println("▶ S2 moving...");
  moveServoSmooth(2, currentS2, S2_POS5, 3000);
  
  Serial.println("▶ S4 moving...");
  moveServoSmooth(4, currentS4, S4_POS5, 3000);
  
  Serial.println("▶ S0 moving...");
  moveServoSmooth(0, currentS0, S0_POS5, 3000);
  
  Serial.println("✓ Step 5 complete\n");
}

void loop() {
  // Check for serial commands
  if (Serial.available()) {
    processCommand();
  }
  
  // Run auto sequence if enabled
  if (isRunning) {
    runStep1();
    delay(2000);
    
    runStep2();
    delay(2000);
    
    runStep3();
    delay(2000);
    
    runStep4();
    delay(2000);
    
    runStep5();
    delay(2000);
    
    Serial.println("↻ CYCLE COMPLETE\n");
  }
  
  delay(10);
}

/* ============================================
   HOW TO USE:
   
   1. Connect via Serial Monitor (9600 baud)
   2. Type HELP to see all commands
   3. Examples:
      - "MOVE 0 110 2000" → Move servo 0 to 110° over 2 seconds
      - "STEP1" → Run step 1
      - "START" → Begin auto sequence
      - "STATUS" → Check positions
   
   HARDWARE CONNECTIONS:
   
   PCA9685 to Arduino:
   - SDA → A4
   - SCL → A5
   - VCC → 5V
   - GND → GND
   
   Servos to PCA9685:
   - Servo 0 Signal → Pin 0
   - Servo 2 Signal → Pin 2
   - Servo 4 Signal → Pin 4
   - All Servo GND → PCA9685 GND
   - All Servo VCC → External 5V Power
   ============================================ */
