#include <SPI.h>
#include <RF24.h>
#include <nRF24L01.h>

RF24 radio(9, 8);
const byte address[6] = "00001";

const int rafalPin = 2;
const int modeButtonPin = 3;
const int triggerPin = 4;

bool prevTrigger = HIGH;
bool prevModeButton = HIGH;
bool prevRafalOn = HIGH; // Za detekciju promjene rafal prekidača

bool rafalActive = false;

unsigned long lastShotTime = 0;
const int rafalDelay = 50; 

unsigned long lastDebounceTime = 0;
const int debounceDelay = 50;

byte mode = 1;
void setup() {
  Serial.begin(9600);

  pinMode(triggerPin, INPUT_PULLUP);
  pinMode(rafalPin, INPUT_PULLUP);
  pinMode(modeButtonPin, INPUT_PULLUP);

  radio.begin();
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(115);
  radio.setRetries(15,15);
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();

  Serial.println("Transmitter spreman - Potpuna detekcija promjena");
}
void loop() {
  bool triggerPressed = (digitalRead(triggerPin) == LOW);
  bool rafalOn = (digitalRead(rafalPin) == LOW);
  bool modeButton = (digitalRead(modeButtonPin) == LOW);

  // === 1. PROMJENA MODA (Button) ===
  if (modeButton && !prevModeButton && (millis() - lastDebounceTime > debounceDelay)) {
    mode++;
    if (mode > 4) mode = 1;
    lastDebounceTime = millis(); 
    Serial.println("\n--- PROMJENA MODA ---");
    sendData(triggerPressed, rafalOn);
  }
  // === 2. PROMJENA RAFAL PREKIDAČA ===
  if (rafalOn != prevRafalOn) {
    Serial.println("\n--- PROMJENA RAFAL MODA ---");
    sendData(triggerPressed, rafalOn);
    prevRafalOn = rafalOn;
  }
  // === 3. TRIGGER (Edge Detection - Pritisak i Otpuštanje) ===
  if (triggerPressed != prevTrigger) {
    if (triggerPressed) {
      Serial.println("\n--- OKIDAČ PRITISNUT ---");
      if (rafalOn) {
        rafalActive = true;
        lastShotTime = millis();
      }
    } else {
      Serial.println("\n--- OKIDAČ OTPUŠTEN ---");
      rafalActive = false;
    }
    // Šaljemo podatak o novom stanju okidača odmah
    sendData(triggerPressed, rafalOn);
  }
  // === 4. KONTINUIRANI RAFAL (Slanje dok se drži) ===
  if (rafalActive && triggerPressed && rafalOn) {
    if (millis() - lastShotTime >= rafalDelay) {
      sendData(triggerPressed, rafalOn);
      lastShotTime = millis();
    }
  }
  prevTrigger = triggerPressed;
  prevModeButton = modeButton;
}
// Funkcija za pakiranje, slanje i ispis svih stanja
void sendData(bool trigger, bool rafal) {
  byte dataToSend = ((mode - 1) * 4) + (rafal * 2) + (trigger * 1);

  bool ok = radio.write(&dataToSend, sizeof(dataToSend));

  // Ispis svakog stanja u Serial Monitor
  Serial.print("PAKET: "); Serial.print(dataToSend);
  Serial.print(" | MOD: "); Serial.print(mode);
  Serial.print(" | RAFAL: "); Serial.print(rafal ? "ON " : "OFF");
  Serial.print(" | TRIG: "); Serial.print(trigger ? "YES" : "NO ");
  Serial.println(ok ? " | [OK]" : " | [FAIL]");
}