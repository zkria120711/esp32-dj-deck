// --- Pin Definitions (ESP32-S3) ---
const int ENC1_CLK = 4;
const int ENC1_DT  = 5;
const int ENC1_SW  = 6;

const int ENC2_CLK = 7;
const int ENC2_DT  = 15;
const int ENC2_SW  = 16;

const int POT1_PIN = 1; // Crossfader
const int POT2_PIN = 2; // Volume / Filter

const int TOUCH1_PIN = 17; // Play A
const int TOUCH2_PIN = 18; // Play B
const int TOUCH3_PIN = 8;  // Cue / Sync

// --- State Tracking ---
int enc1Pos = 0, enc2Pos = 0;
int lastEnc1Clk, lastEnc2Clk;
int lastPot1 = -1, lastPot2 = -1;

void setup() {
  Serial.begin(115200);

  pinMode(ENC1_CLK, INPUT_PULLUP);
  pinMode(ENC1_DT,  INPUT_PULLUP);
  pinMode(ENC1_SW,  INPUT_PULLUP);

  pinMode(ENC2_CLK, INPUT_PULLUP);
  pinMode(ENC2_DT,  INPUT_PULLUP);
  pinMode(ENC2_SW,  INPUT_PULLUP);

  pinMode(TOUCH1_PIN, INPUT_PULLUP);
  pinMode(TOUCH2_PIN, INPUT_PULLUP);
  pinMode(TOUCH3_PIN, INPUT_PULLUP);

  lastEnc1Clk = digitalRead(ENC1_CLK);
  lastEnc2Clk = digitalRead(ENC2_CLK);

  Serial.println("DJ Controller Ready! Move knobs, click encoders, or press buttons.");
}

void loop() {
  int currentEnc1Clk = digitalRead(ENC1_CLK);
  if (currentEnc1Clk != lastEnc1Clk && currentEnc1Clk == LOW) {
    if (digitalRead(ENC1_DT) != currentEnc1Clk) enc1Pos++;
    else enc1Pos--;
    Serial.printf("ENC 1 (Deck A): %d\n", enc1Pos);
  }
  lastEnc1Clk = currentEnc1Clk;

  int currentEnc2Clk = digitalRead(ENC2_CLK);
  if (currentEnc2Clk != lastEnc2Clk && currentEnc2Clk == LOW) {
    if (digitalRead(ENC2_DT) != currentEnc2Clk) enc2Pos++;
    else enc2Pos--;
    Serial.printf("ENC 2 (Deck B): %d\n", enc2Pos);
  }
  lastEnc2Clk = currentEnc2Clk;

  int pot1Val = map(analogRead(POT1_PIN), 0, 4095, 0, 127);
  if (abs(pot1Val - lastPot1) >= 2) {
    lastPot1 = pot1Val;
    Serial.printf("POT 1 (Crossfader): %d\n", pot1Val);
  }

  int pot2Val = map(analogRead(POT2_PIN), 0, 4095, 0, 127);
  if (abs(pot2Val - lastPot2) >= 2) {
    lastPot2 = pot2Val;
    Serial.printf("POT 2 (Filter/Vol): %d\n", pot2Val);
  }

  static unsigned long lastBtnTime = 0;
  if (millis() - lastBtnTime > 200) {
    if (digitalRead(ENC1_SW) == LOW)    { Serial.println("BTN: Encoder 1 Clicked"); lastBtnTime = millis(); }
    if (digitalRead(ENC2_SW) == LOW)    { Serial.println("BTN: Encoder 2 Clicked"); lastBtnTime = millis(); }
    if (digitalRead(TOUCH1_PIN) == LOW) { Serial.println("TOUCH 1: Play/Pause A");  lastBtnTime = millis(); }
    if (digitalRead(TOUCH2_PIN) == LOW) { Serial.println("TOUCH 2: Play/Pause B");  lastBtnTime = millis(); }
    if (digitalRead(TOUCH3_PIN) == LOW) { Serial.println("TOUCH 3: Cue / Sync");    lastBtnTime = millis(); }
  }

  delay(5);
}
