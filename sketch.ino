#include <DHT.h>

#define DHT_PIN   2
#define DHT_TYPE  DHT22
#define LED_PIN   8const int TRIG = 9, ECHO = 10;
const int BUZZER = 8, GREEN_LED = 6, RED_LED = 7;

const unsigned long READ_INTERVAL_MS = 100;
const unsigned long BEEP_INTERVAL_MS = 500;
const int CAUTION_CM = 100;
const int DANGER_CM  = 40;

unsigned long lastRead = 0, lastBeep = 0;
bool beepOn = false;
long distance = 999;

long readCm() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);   // 30 ms timeout
  return us == 0 ? 999 : us / 58;         // no echo = nothing in range
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
}

void loop() {
  unsigned long now = millis();

  // 1. Read the sensor every 100 ms
  if (now - lastRead >= READ_INTERVAL_MS) {
    lastRead = now;
    distance = readCm();
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  // 2. Respond to the reading
  if (distance < DANGER_CM) {                 // DANGER
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    tone(BUZZER, 1000);
  } else if (distance < CAUTION_CM) {         // CAUTION
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    if (now - lastBeep >= BEEP_INTERVAL_MS) {
      lastBeep = now;
      beepOn = !beepOn;
      if (beepOn) tone(BUZZER, 1000); else noTone(BUZZER);
    }
  } else {                                    // CLEAR
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    noTone(BUZZER);
    beepOn = false;
  }
}
