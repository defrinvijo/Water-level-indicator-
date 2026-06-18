// Water Level Sensors
const int level25 = 2;
const int level50 = 3;
const int level75 = 4;
const int level100 = 5;

// Outputs
const int greenLED = 8;
const int yellowLED = 9;
const int redLED = 10;
const int buzzer = 11;
const int relayPump = 12;

// Manual Override
const int manualSwitch = 6;

bool pumpState = false;

void setup() {

  pinMode(level25, INPUT);
  pinMode(level50, INPUT);
  pinMode(level75, INPUT);
  pinMode(level100, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(relayPump, OUTPUT);
  pinMode(manualSwitch, INPUT_PULLUP);

  Serial.begin(9600);

  digitalWrite(relayPump, LOW);
}

void loop() {

  int L25 = digitalRead(level25);
  int L50 = digitalRead(level50);
  int L75 = digitalRead(level75);
  int L100 = digitalRead(level100);

  bool manualMode = (digitalRead(manualSwitch) == LOW);

  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);

  if (L25) {
    digitalWrite(greenLED, HIGH);
  }

  if (L50) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, HIGH);
  }

  if (L75) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, HIGH);
  }

  if (L100) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, HIGH);
  }

  // Automatic Pump Control
  if (!manualMode) {

    if (!L25) {
      digitalWrite(relayPump, HIGH);
      pumpState = true;
    }

    if (L100) {
      digitalWrite(relayPump, LOW);
      pumpState = false;

      tone(buzzer, 1000);
      delay(1000);
      noTone(buzzer);
    }
  }

  // Manual Override
  else {
    digitalWrite(relayPump, HIGH);
    pumpState = true;
  }

  // Display Water Level
  Serial.println("----- Tank Status -----");

  if (L100)
    Serial.println("Level: 100% FULL");
  else if (L75)
    Serial.println("Level: 75%");
  else if (L50)
    Serial.println("Level: 50%");
  else if (L25)
    Serial.println("Level: 25%");
  else
    Serial.println("Level: EMPTY");

  Serial.print("Pump: ");
  Serial.println(pumpState ? "ON" : "OFF");

  delay(1000);
}