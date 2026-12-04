#include <SPI.h>
#include <RF24.h>
#include <nRF24L01.h>

RF24 radio(9, 8); 
const byte address[6] = "00001";

// Izlazni pinovi za 4-bitni broj
const int bit3Pin = 5; // MSB
const int bit2Pin = 4;
const int bit1Pin = 3;
const int bit0Pin = 2; // LSB
void setup() {
  Serial.begin(9600);

  pinMode(bit3Pin, OUTPUT);
  pinMode(bit2Pin, OUTPUT);
  pinMode(bit1Pin, OUTPUT);
  pinMode(bit0Pin, OUTPUT);

  digitalWrite(bit3Pin, LOW);
  digitalWrite(bit2Pin, LOW);
  digitalWrite(bit1Pin, LOW);
  digitalWrite(bit0Pin, LOW);

  if (!radio.begin()) {
    Serial.println("Radio nije pronaden!");
    while (1) {}
  }
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(115);
  radio.setRetries(15, 15);
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();

  Serial.println("Receiver spreman");
}
void loop() {
  if (radio.available()) {
    byte receivedData = 0;
    radio.read(&receivedData, sizeof(receivedData));

    // Koristi samo donja 4 bita
    receivedData = receivedData & 0x0F;

    // Slanje bitova na izlazne pinove
    digitalWrite(bit0Pin, receivedData & 0b0001);         // pin 2 = bit 0
    digitalWrite(bit1Pin, (receivedData >> 1) & 0b0001);  // pin 3 = bit 1
    digitalWrite(bit2Pin, (receivedData >> 2) & 0b0001);  // pin 4 = bit 2
    digitalWrite(bit3Pin, (receivedData >> 3) & 0b0001);  // pin 5 = bit 3

    // Debug ispis
    Serial.print("Primljeno: ");
    Serial.print(receivedData);
    Serial.print(" | BIN: ");
    Serial.print((receivedData >> 3) & 1);
    Serial.print((receivedData >> 2) & 1);
    Serial.print((receivedData >> 1) & 1);
    Serial.println((receivedData >> 0) & 1);
  }
}