/* Pings the HC-SR04 ultrasonic sensor and prints the distance in cm through
the Serial. Blinks the onboard LED when something gets under 6cm. */

/*Inspired by a tutorial created by Rui Santos, https://randomnerdtutorials.com*/

const int TRIG_PIN = 5;
const int ECHO_PIN = 4;  // The data pin
long duration, cm;
int iteration = 0;
const int LED_PIN = 2; 

void setup() {
  //Serial Port begin
  Serial.begin(115200);
  //Define inputs and outputs
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // The sensor is triggered by a HIGH pulse of 10 or more microseconds.
  // Give a short LOW pulse beforehand to ensure a clean HIGH pulse:
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read the signal from the sensor: duration is the time in microseconds
  duration = pulseIn(ECHO_PIN, HIGH);

  // Convert the time into a distance
  cm = (duration / 2) / 29.1;  // Divide by 29.1 or multiply by 0.0343

  Serial.print(cm);
  Serial.print("cm");
  if (cm < 6) { /* Detect if object is closer than 6cm */
    Serial.print(" | Woah! Getting close!");

    switch (iteration) { /* Switch between LED_PIN states to flash it */
      case 1:
        digitalWrite(LED_PIN, 1);
        iteration = 0;
        break;
      case 0:
        digitalWrite(LED_PIN, 0);
        iteration = 1;
        break;
    }
  }
  Serial.println();

  delay(250);
}