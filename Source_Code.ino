
// IR Break-Beam Object Counter
// Arduino Uno R3

// Pin declarations
const int irPin = 2;
const int resetButton = 3;
const int greenLED = 8;
const int redLED = 9;
const int buzzer = 10;

// Sensor configuration
const int BLOCKED = HIGH;

// Object counter
unsigned long objectCount = 0;

// Sensor state variables
int currentState;
int previousState;
int stableState;

// Timing variables
unsigned long lastChangeTime = 0;
unsigned long buzzerStartTime = 0;

const unsigned long debounceTime = 30;
const unsigned long buzzerDuration = 150;

bool buzzerActive = false;

// Reset button variables
int lastButtonReading = HIGH;
int stableButtonState = HIGH;
unsigned long buttonChangeTime = 0;

void setup()
{
  // Configure input pins
  pinMode(irPin, INPUT_PULLUP);
  pinMode(resetButton, INPUT_PULLUP);

  // Configure output pins
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // Start serial communication
  Serial.begin(9600);

  // Read initial sensor state
  previousState = digitalRead(irPin);
  stableState = previousState;

  // Initial LED and buzzer conditions
  digitalWrite(greenLED, stableState != BLOCKED);
  digitalWrite(redLED, stableState == BLOCKED);
  digitalWrite(buzzer, LOW);

  Serial.println("-------------------------");
  Serial.println("IR OBJECT COUNTER SYSTEM");
  Serial.println("-------------------------");
  Serial.println("System Ready!");
  Serial.println("Object Count: 0");
}

void loop()
{
  unsigned long currentTime = millis();

  // Read IR receiver output
  currentState = digitalRead(irPin);

  // Detect a change in sensor state
  if (currentState != previousState)
  {
    lastChangeTime = currentTime;
    previousState = currentState;
  }

  // Debounce the sensor signal
  if (currentTime - lastChangeTime >= debounceTime)
  {
    if (currentState != stableState)
    {
      stableState = currentState;

      // Detect a new object
      if (stableState == BLOCKED)
      {
        objectCount++;

        Serial.println("Object Detected!");
        Serial.print("Object Count: ");
        Serial.println(objectCount);

        // Activate buzzer
        digitalWrite(buzzer, HIGH);
        buzzerActive = true;
        buzzerStartTime = currentTime;
      }
      else
      {
        Serial.println("Beam Clear");
      }
    }
  }

  // Control status LEDs
  if (stableState == BLOCKED)
  {
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);
  }
  else
  {
    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);
  }

  // Automatically turn off buzzer
  if (buzzerActive &&
      currentTime - buzzerStartTime >= buzzerDuration)
  {
    digitalWrite(buzzer, LOW);
    buzzerActive = false;
  }

  // Read reset push button
  int buttonReading = digitalRead(resetButton);

  // Detect button state changes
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

      // Reset count when button is pressed
      if (stableButtonState == LOW)
      {
        objectCount = 0;

        digitalWrite(buzzer, LOW);
        buzzerActive = false;

        Serial.println("-------------------------");
        Serial.println("COUNTER RESET SUCCESSFUL");
        Serial.println("Object Count: 0");
        Serial.println("-------------------------");
      }
    }
  }
}
