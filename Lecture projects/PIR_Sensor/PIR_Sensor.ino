/* Reads the PIR motion sensor and prints through the Serial whether
it currently sees motion. (HIGH, LOW eg.) */

/* PIR ...Passive InfraRed sensor or something */
const int PIR_PIN = 4;

void setup() {
	Serial.begin(115200);
	pinMode(PIR_PIN, INPUT);
}

void loop() {
	int val = digitalRead(PIR_PIN);
	if (val == HIGH) {
		Serial.println("HIGH, Gotcha! Motion detected");
	}
	else {
		Serial.println("LOW");
	}
	delay(200);
}
