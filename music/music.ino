int potPin = A0;
int buzzerPin = 11;
int buttonPin = 12;

// C major
int majorScale[] = {262, 294, 330, 349, 392, 440, 494, 523};
// C minor
int minorScale[] = {262, 294, 311, 349, 392, 415, 466, 523};

int totalNotes = 8;
bool isMinor = false;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT);
  Serial.begin(9600); 
}

void loop() {
  // Change key
  if (digitalRead(buttonPin) == HIGH) {
    isMinor = !isMinor; 
    delay(200); // Debounce
  }

  int rawValue = analogRead(potPin);
  int noteIndex = map(rawValue, 0, 1023, 0, totalNotes - 1);
  
  int currentNote = isMinor ? minorScale[noteIndex] : majorScale[noteIndex];

  Serial.print("Value: ");
  Serial.println(rawValue); 

  tone(buzzerPin, currentNote);
  delay(10);
}