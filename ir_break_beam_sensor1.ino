
const int irPin = 2;
const int resetButton = 3;
const int greenLED = 8;
const int redLED = 9;
const int buzzer = 10;

const int BLOCKED = LOW;

unsigned long objectCount = 0;

int previousState;
int stableState;

unsigned long lastChangeTime = 0;
const unsigned long debounceTime = 30;

int lastButtonReading = HIGH;
int stableButtonState = HIGH;
unsigned long buttonChangeTime = 0;

void setup()
{
  pinMode(irPin, INPUT_PULLUP);
  pinMode(resetButton, INPUT_PULLUP);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);

  previousState = digitalRead(irPin);
  stableState = previousState;

  Serial.println("IR OBJECT COUNTER");
  Serial.println("System Ready!");
  Serial.println("Object Count: 0");
}

void loop()
{
  unsigned long currentTime = millis();

  int currentState = digitalRead(irPin);

  // Detect sensor state change
  if (currentState != previousState)
  {
    lastChangeTime = currentTime;
    previousState = currentState;
  }

  // Debounce sensor input
  if (currentTime - lastChangeTime >= debounceTime)
  {
    if (currentState != stableState)
    {
      stableState = currentState;

      if (stableState == BLOCKED)
      {
        objectCount++;

        Serial.println("Object Detected!");
        Serial.print("Object Count: ");
        Serial.println(objectCount);

        tone(buzzer, 1000, 150);
      }
      else
      {
        Serial.println("Beam Clear");
      }
    }
  }

  // LED status indication
  digitalWrite(redLED, stableState == BLOCKED);
  digitalWrite(greenLED, stableState != BLOCKED);

  // Read reset button
  int buttonReading = digitalRead(resetButton);

  if (buttonReading != lastButtonReading)
  {
    buttonChangeTime = currentTime;
    lastButtonReading = buttonReading;
  }

  // Debounce reset button
  if (currentTime - buttonChangeTime >= debounceTime)
  {
    if (buttonReading != stableButtonState)
    {
      stableButtonState = buttonReading;

      if (stableButtonState == LOW)
      {
        objectCount = 0;

        noTone(buzzer);

        Serial.println("Counter Reset!");
        Serial.println("Object Count: 0");
      }
    }
  }
}
