const uint8_t PIN_B = 12;
const uint8_t PIN_A = 13;

bool isRunning = false;
int repetitions = 0;
int currentRep = 0;

enum MotionMode {
  MODE_NONE,
  MODE_FLEX_EXT,
  MODE_OTHER_JOINTS
};

MotionMode currentMode = MODE_NONE;

void setup() {
  pinMode(PIN_A, OUTPUT);
  pinMode(PIN_B, OUTPUT);
  Serial.begin(9600);
  stopMotion();
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd.length() > 0) {
      if (cmd[0] == 'S') {
        stopMotion();
        Serial.println("Motion stopped.");
      }
      else if (cmd.startsWith("FE")) {
        int reps = extractNumber(cmd);
        if (reps <= 0) reps = 1;
        currentMode = MODE_FLEX_EXT;
        startMotion(reps);
      }
      else if (cmd.startsWith("OJ")) {   // Command for "Other Joints"
        int reps = extractNumber(cmd);
        if (reps <= 0) reps = 1;
        currentMode = MODE_OTHER_JOINTS;
        startMotion(reps);
      }
    }
  }

  if (isRunning) {
    for (; currentRep < repetitions && isRunning; currentRep++) {

      if (currentMode == MODE_FLEX_EXT) {
        digitalWrite(PIN_A, HIGH);
        digitalWrite(PIN_B, HIGH);
        delayWithStop(6000);
        if (!isRunning) return;

        digitalWrite(PIN_A, LOW);
        digitalWrite(PIN_B, HIGH);
        delayWithStop(13000);
        if (!isRunning) return;

        digitalWrite(PIN_A, HIGH);
        digitalWrite(PIN_B, HIGH);
        delayWithStop(2000);
        if (!isRunning) return;

        digitalWrite(PIN_A, LOW);
        digitalWrite(PIN_B, LOW);
        delayWithStop(8000);
        if (!isRunning) return;
      }
      else if (currentMode == MODE_OTHER_JOINTS) {
        digitalWrite(PIN_A, HIGH);
        digitalWrite(PIN_B, HIGH);
        delayWithStop(8000);
        if (!isRunning) return;

        digitalWrite(PIN_A, LOW);
        digitalWrite(PIN_B, LOW);
        delayWithStop(8000);
        if (!isRunning) return;
      }
    }

    if (currentRep >= repetitions) {
      stopMotion();
      Serial.println("Motion completed.");
    }
  }
}

void startMotion(int reps) {
  repetitions = reps;
  currentRep = 0;
  isRunning = true;
}

void stopMotion() {
  isRunning = false;
  currentMode = MODE_NONE;
  digitalWrite(PIN_A, LOW);
  digitalWrite(PIN_B, LOW);
}

void delayWithStop(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    if (Serial.available()) {
      String cmd = Serial.readStringUntil('\n');
      cmd.trim();
      if (cmd.length() > 0 && cmd[0] == 'S') {
        stopMotion();
        Serial.println("Motion stopped during delay.");
        return;
      }
    }
  }
}

int extractNumber(const String &s) {
  int num = 0;
  bool foundDigit = false;
  for (uint16_t i = 0; i < s.length(); i++) {
    if (isDigit(s[i])) {
      foundDigit = true;
      num = num * 10 + (s[i] - '0');
    } else if (foundDigit) break;
  }
  return foundDigit ? num : 0;
}