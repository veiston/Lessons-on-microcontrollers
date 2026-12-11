/* Reads the DHT11 and prints through the Serial the temperature
and humidity every 2 seconds. */

#include <DHT.h>

const int DHT_PIN = 4;
const int DHT_TYPE = DHT11;

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  delay(2000);

  float humidity = dht.readHumidity(); /* This seems to be bullshit for now */
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Sensor read failed :()");
    return;
  }

  Serial.printf("Humidity: %.1f%%  Temperature: %.1f°C\n", humidity, temperature);
}