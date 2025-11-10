#define dirPin 2
#define stepPin 3
#define enablePin 4

// Control pins
#define directionPin 7
#define stopPin 8
#define startPin 9

// Limit switch pins
#define backwardLimitPin 10  // Proximity sensor for CLOSE limit
#define forwardLimitPin 11   // Proximity sensor for OPEN limit

int stepSpeed = 1500;
int minPulseWidth = 100;
bool motorRunning = false; // Motor stopped by default
bool currentDirection = LOW; // LOW = OPEN (Forward), HIGH = CLOSE (Backward)
bool holdingTorque = true;

// Limit switch states
bool closeLimitTriggered = false;
bool openLimitTriggered = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(enablePin, OUTPUT);
  pinMode(directionPin, INPUT_PULLUP);
  pinMode(stopPin, INPUT_PULLUP);
  pinMode(startPin, INPUT_PULLUP);
  
  // Setup limit switch pins
  pinMode(backwardLimitPin, INPUT_PULLUP);
  pinMode(forwardLimitPin, INPUT_PULLUP);
  
  digitalWrite(enablePin, LOW);
  digitalWrite(dirPin, currentDirection);
  
  Serial.println(F("DEVICE ID: DRONE_PAD_CONTROLLER_001"));
  Serial.println(F("NEMA 23 Drone Pad Controller Ready"));
  Serial.println(F("Commands: OPEN, CLOSE, STOP, STATUS, HELP"));
  Serial.println(F("Speed: 100-10000"));
  Serial.println(F("Limit switches configured"));
}

void loop() {
  checkLimitSwitches();
  checkPinControls();
  checkSerialCommands();
  
  if (motorRunning && !isMovementBlocked()) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(minPulseWidth);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(stepSpeed);
  } else {
    if (holdingTorque) {
      digitalWrite(enablePin, LOW);
    } else {
      digitalWrite(enablePin, HIGH);
    }
    delay(10);
  }
}

void checkLimitSwitches() {
  // Read limit switches (assuming HIGH when triggered)
  closeLimitTriggered = digitalRead(backwardLimitPin) == HIGH;
  openLimitTriggered = digitalRead(forwardLimitPin) == HIGH;
  
  // Stop motor if limit is reached in current direction
  if ((currentDirection == HIGH && closeLimitTriggered) || 
      (currentDirection == LOW && openLimitTriggered)) {
    if (motorRunning) {
      motorRunning = false;
      
      // Print completion message based on which limit was triggered
      if (currentDirection == LOW && openLimitTriggered) {
        Serial.println(F("OPEN_COMPLETE"));
      } else if (currentDirection == HIGH && closeLimitTriggered) {
        Serial.println(F("CLOSE_COMPLETE"));
      }
    }
  }
}

bool isMovementBlocked() {
  // Block CLOSE movement if close limit is triggered
  if (currentDirection == HIGH && closeLimitTriggered) {
    return true;
  }
  
  // Block OPEN movement if open limit is triggered  
  if (currentDirection == LOW && openLimitTriggered) {
    return true;
  }
  
  return false;
}

void checkSerialCommands() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();
    
    if (command == "OPEN") {
      // Start OPEN movement if open limit is not triggered
      if (!openLimitTriggered) {
        currentDirection = LOW;
        digitalWrite(dirPin, currentDirection);
        motorRunning = true;
        digitalWrite(enablePin, LOW);
        Serial.println(F("OPENING"));
      } else {
        Serial.println(F("OPEN limit active - cannot open"));
      }
    }
    else if (command == "CLOSE") {
      // Start CLOSE movement if close limit is not triggered
      if (!closeLimitTriggered) {
        currentDirection = HIGH;
        digitalWrite(dirPin, currentDirection);
        motorRunning = true;
        digitalWrite(enablePin, LOW);
        Serial.println(F("CLOSING"));
      } else {
        Serial.println(F("CLOSE limit active - cannot close"));
      }
    }
    else if (command == "DIR") {
      bool newDirection = !currentDirection;
      currentDirection = newDirection;
      digitalWrite(dirPin, currentDirection);
      Serial.println(currentDirection ? F("Direction: CLOSE") : F("Direction: OPEN"));
      Serial.println(F("Use OPEN/CLOSE to start"));
    }
    else if (command == "STOP") {
      motorRunning = false;
      Serial.println(F("STOPPED"));
    }
    else if (command == "HOLD ON") {
      holdingTorque = true;
      digitalWrite(enablePin, LOW);
      Serial.println(F("Hold ON"));
    }
    else if (command == "HOLD OFF") {
      holdingTorque = false;
      Serial.println(F("Hold OFF"));
    }
    else if (command == "HELP") {
      printHelp();
    }
    else if (command == "STATUS") {
      Serial.print(F("Running:"));
      Serial.print(motorRunning ? F("YES") : F("NO"));
      Serial.print(F(" Direction:"));
      Serial.print(currentDirection ? F("CLOSE") : F("OPEN"));
      Serial.print(F(" Speed:"));
      Serial.print(stepSpeed);
      Serial.print(F(" CLOSE_Limit:"));
      Serial.print(closeLimitTriggered ? F("TRIGGERED") : F("OK"));
      Serial.print(F(" OPEN_Limit:"));
      Serial.println(openLimitTriggered ? F("TRIGGERED") : F("OK"));
    }
    else if (command == "LIMITS") {
      Serial.print(F("CLOSE limit: "));
      Serial.println(closeLimitTriggered ? F("TRIGGERED") : F("OK"));
      Serial.print(F("OPEN limit: "));
      Serial.println(openLimitTriggered ? F("TRIGGERED") : F("OK"));
    }
    else {
      int newSpeed = command.toInt();
      if (newSpeed >= 100 && newSpeed <= 10000) {
        stepSpeed = newSpeed;
        Serial.print(F("Speed set to: "));
        Serial.println(stepSpeed);
      } else {
        Serial.println(F("Unknown command - Type HELP"));
      }
    }
  }
}

void printHelp() {
  Serial.println(F("===== DRONE PAD CONTROLLER ====="));
  Serial.println(F("OPEN - Start opening the pad"));
  Serial.println(F("CLOSE - Start closing the pad"));
  Serial.println(F("STOP - Stop motor"));
  Serial.println(F("DIR - Change direction (stays stopped)"));
  Serial.println(F("100-10000 - Set speed"));
  Serial.println(F("HOLD ON/OFF - Holding torque"));
  Serial.println(F("STATUS - Show motor & limit info"));
  Serial.println(F("LIMITS - Check limit switches"));
  Serial.println(F("HELP - Show this help"));
  Serial.println(F(""));
  Serial.println(F("Status Messages:"));
  Serial.println(F("OPENING - Pad opening"));
  Serial.println(F("CLOSING - Pad closing"));
  Serial.println(F("OPEN_COMPLETE - Fully opened"));
  Serial.println(F("CLOSE_COMPLETE - Fully closed"));
  Serial.println(F("STOPPED - Motor stopped"));
}

void checkPinControls() {
  static bool lastDir = HIGH, lastStop = HIGH, lastStart = HIGH;
  static unsigned long lastTime = 0;
  
  bool dir = digitalRead(directionPin);
  bool stp = digitalRead(stopPin);
  bool sta = digitalRead(startPin);
  
  if (millis() - lastTime > 200) {
    if (dir == LOW && lastDir == HIGH) {
      bool newDirection = !currentDirection;
      currentDirection = newDirection;
      digitalWrite(dirPin, currentDirection);
      Serial.println(currentDirection ? F("Direction: CLOSE") : F("Direction: OPEN"));
      Serial.println(F("Use OPEN/CLOSE to start"));
      lastTime = millis();
    }
    
    if (stp == LOW && lastStop == HIGH) {
      motorRunning = false;
      Serial.println(F("STOPPED"));
      lastTime = millis();
    }
    
    if (sta == LOW && lastStart == HIGH) {
      if (!isMovementBlocked()) {
        motorRunning = true;
        digitalWrite(enablePin, LOW);
        Serial.println(F("Motor Started"));
      } else {
        Serial.println(F("Start blocked by limit switch"));
      }
      lastTime = millis();
    }
  }
  
  lastDir = dir;
  lastStop = stp;
  lastStart = sta;
}