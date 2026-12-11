/* Reads the light level captured by the sensor
and print's through the Serial a boundary based 
representation of the incoming light amount. (Bright, dark eg.) */

const int LDR_PIN = 34;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  int value = analogRead(LDR_PIN);

  Serial.print("LDR: ");
  Serial.print(value);
  Serial.print(" - ");

  if (value < 500) Serial.println("Dark");
  else if (value < 1500) Serial.println("Dim");
  else if (value < 3000) Serial.println("Light");
  else Serial.println("Bright");

  delay(500);
}
