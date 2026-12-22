const int SHOW_PINS[] = {2, 3, 4};
const int BTN_PINS[] = {5, 6, 7};
const int LED_FEEDBACK[] = {12, 11, 10};

const int MAX_STEPS = 10;
byte sequence[MAX_STEPS];
byte player[MAX_STEPS];
byte seqLength;
byte playerIndex;
bool gameOver = false;
bool sequenceShown = false;


unsigned long lastDebounceTime[3] = {0,0,0};
bool lastButtonState[3] = {HIGH, HIGH, HIGH};
bool buttonState[3] = {HIGH, HIGH, HIGH};
bool lastStableState[3] = {HIGH, HIGH, HIGH};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++) {
    pinMode(SHOW_PINS[i], OUTPUT);
    pinMode(LED_FEEDBACK[i], OUTPUT);
    pinMode(BTN_PINS[i], INPUT_PULLUP);
  }
  randomSeed(analogRead(A0));
  newRound();
  Serial.println("=== Игра началась ===");
}

void loop() {
  static unsigned long lastDebug = 0;
  if (millis() - lastDebug > 200) {
    lastDebug = millis();
    Serial.print("Состояния кнопок (5,6,7): ");
    for (int i=0; i<3; i++) {
      Serial.print(digitalRead(BTN_PINS[i]) ? "HIGH " : "LOW  ");
    }
    Serial.println();
  }

  if (gameOver) {
    delay(2000);
    newRound();
    Serial.println("=== Новая игра ===");
    return;
  }

  if (!sequenceShown) {
    showSequence();
    sequenceShown = true;
  }

  int btnPressed = getButtonPress();
  if (btnPressed != -1) {
    player[playerIndex] = btnPressed;
    int ledIndex = btnPressed - 2;
    int ledPin = LED_FEEDBACK[ledIndex];
    digitalWrite(ledPin, HIGH);
    Serial.print("Нажата кнопка ");
    Serial.print(btnPressed);
    Serial.print(" (пин ");
    Serial.print(BTN_PINS[btnPressed-2]);
    Serial.print(") -> светодиод ");
    Serial.println(ledPin);
    delay(1000);
    digitalWrite(ledPin, LOW);
    
    if (player[playerIndex] != sequence[playerIndex]) {
      Serial.print("Ошибка! Ожидалось ");
      Serial.print(sequence[playerIndex]);
      Serial.print(", получено ");
      Serial.println(player[playerIndex]);
      loseGame();
      return;
    }
    Serial.println("Правильно!");
    playerIndex++;
    if (playerIndex == seqLength) {
      Serial.println("Победа!");
      winGame();
      return;
    }
  }
}

int getButtonPress() {
  unsigned long now = millis();
  for (int i = 0; i < 3; i++) {
    int reading = digitalRead(BTN_PINS[i]);
    if (reading != lastButtonState[i]) {
      lastDebounceTime[i] = now;
      lastButtonState[i] = reading;
    }
    if ((now - lastDebounceTime[i]) > 50) {
      if (reading != lastStableState[i]) {
        lastStableState[i] = reading;
        if (reading == LOW) {
          return i + 2;
        }
      }
    }
  }
  return -1;
}

void newRound() {
  seqLength = random(3, 6);
  for (byte i=0; i<seqLength; i++) sequence[i] = random(2,5);
  playerIndex = 0;
  gameOver = false;
  sequenceShown = false;
  for (int i=0; i<3; i++) {
    lastStableState[i] = HIGH;
    lastButtonState[i] = HIGH;
    lastDebounceTime[i] = 0;
  }
}

void showSequence() {
  for (byte i=0; i<seqLength; i++) {
    int val = sequence[i];
    int pin = SHOW_PINS[val-2];
    digitalWrite(pin, HIGH);
    delay(500);
    digitalWrite(pin, LOW);
    delay(200);
  }
  delay(500);
}

void winGame() { ь
  digitalWrite(10, HIGH);
  delay(5000);
  digitalWrite(10, LOW);
}

void loseGame() {
  gameOver = true;
  digitalWrite(12, HIGH);
  delay(5000);
  digitalWrite(12, LOW);
}