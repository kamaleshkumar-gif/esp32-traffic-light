const int RED = 25;
const int YELLOW = 26;
const int GREEN = 27;
const int WALK = 33;   // blue LED
const int BUTTON = 4;  // pressed = LOW

bool walkRequested = false;

void waitFor(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    if (digitalRead(BUTTON) == LOW && !walkRequested) {
      walkRequested = true;
      Serial.println("Walk requested");
    }
    delay(10);
  }
}

void setLights(bool r, bool y, bool g, bool w) {
  digitalWrite(RED, r);
  digitalWrite(YELLOW, y);
  digitalWrite(GREEN, g);
  digitalWrite(WALK, w);
}

void setup() {
  Serial.begin(115200);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(WALK, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  Serial.println("Traffic light ready");
}

void loop() {
  setLights(LOW, LOW, HIGH, LOW);   // green
  waitFor(5000);

  setLights(LOW, HIGH, LOW, LOW);   // yellow
  waitFor(2000);

  bool walkNow = walkRequested;
  walkRequested = false;

  setLights(HIGH, LOW, LOW, LOW);   // red
  for (int i = 0; i < 10; i++) {
    digitalWrite(WALK, walkNow && i % 2 == 0);  // blue blink
    waitFor(500);
  }

  if (walkNow) walkRequested = false;
}
