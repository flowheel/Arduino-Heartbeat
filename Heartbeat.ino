const int sensorPin = A0;

int signalValue = 0;
int threshold = 550;   // Adjust this based on your readings
bool pulseDetected = false;

unsigned long lastBeatTime = 0;
unsigned long currentTime = 0;
int bpm = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  signalValue = analogRead(sensorPin);
  currentTime = millis();

  // Print raw signal (useful for tuning threshold)
  Serial.println(signalValue);

  // Detect rising edge (heartbeat)
  if (signalValue > threshold && !pulseDetected) {
    pulseDetected = true;

    unsigned long timeBetweenBeats = currentTime - lastBeatTime;
    lastBeatTime = currentTime;

    if (timeBetweenBeats > 300) { // ignore noise (too fast)
      bpm = 60000 / timeBetweenBeats;

      Serial.print("BPM: ");
      Serial.println(bpm);
    }
  }

  // Reset detection when signal drops
  if (signalValue < threshold) {
    pulseDetected = false;
  }

  delay(10);
}
