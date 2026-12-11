/* Writes a line of text
to the 128x64 OLED (SSD1306) over I2C
and leaves it on the screen. */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup()
{
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.clearDisplay();

  display.setCursor(0, 0);
  display.print("Hei, maailma!!");
  display.display();
}

void loop() {}