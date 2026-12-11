/* Reads the soil moisture sensor and prints through the Serial a percentage
plus a boundary based word for how wet it is. (Dry, Wet eg.) */

const int SOIL_PIN = 34;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  int percent = map(raw, 4095, 0, 0, 100); /* dry=4095→0%, wet=0→100% */

  Serial.print("Raw: ");
  Serial.print(raw);
  Serial.print("  Moisture: ");
  Serial.print(percent);
  Serial.print("%  Status: ");

  if (percent < 30)
    Serial.println("Dry");
  else if (percent < 70)
    Serial.println("Moist");
  else
    Serial.println("Wet");

  delay(2000);
}
