/* Reads the microphone fast and prints each sample through the Serial
so the plotter draws the waveform. Flags it when the sound clips. */

/* Let's open the serial plotter (Not monitor) to see the wavefrom! */

const int MIC_PIN = 34; /* For some fucking reason the working pin is 32 when 34 selected */

void setup() {
	Serial.begin(19200);
	analogReadResolution(12);
}

void loop() {
	int v = analogRead(MIC_PIN);
	if (v != 4095) {
		Serial.println(v);
	} 
	else {
		Serial.print(v);
		Serial.println(" Clipping, TOO LOUD");
	}
	delayMicroseconds(25);  // kHz Sampling rate
}