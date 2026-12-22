const int BUTTON_PIN = 2;
const int BUZZER_PIN = 8;
const int LED_PIN = 9;
const unsigned long DEBOUNCE_MS = 50;

int lastReading = HIGH;   // raw value from the previous loop
int buttonState = HIGH;   // debounced value
unsigned long lastChangeTime = 0;
unsigned int visitorCount = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // pressed = LOW
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Doorbell ready");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {       // signal changed, restart timer
    lastChangeTime = millis();
    lastReading = reading;
  }

  // accept the value only after it stays steady for 50 ms
  if (millis() - lastChangeTime > DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {         // count the press, not the release
      visitorCount++;
      Serial.print("Visitor count: ");
      Serial.println(visitorCount);
      ringDoorbell();
    }
  }
}

void ringDoorbell() {
  int notes[] = {659, 523, 659, 784};      // Hz
  int durations[] = {250, 350, 200, 400};  // ms

  Serial.println("Playing tone, LED ON");
  digitalWrite(LED_PIN, HIGH);
  for (int i = 0; i < 4; i++) {
    tone(BUZZER_PIN, notes[i], durations[i]);
    delay(durations[i] + 50);
  }
  noTone(BUZZER_PIN);
  digitalWrite(LED_PIN, LOW);
  Serial.println("LED OFF");
}
