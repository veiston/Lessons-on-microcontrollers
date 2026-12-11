/* Sends your typed message plus the DHT11 temp & humidity to a local Ollama over WiFi
(Host and ESP32 must be on the same network),
then prints the reply and animates a little face on the OLED. */

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Connect to wifi
const char *ssid = "WIFI_NAME";
const char *password = "WIFI_SUPER_SECRET_PASSWORD";
const int DHT_PIN = 4;
const int DHT_TYPE = DHT11;
int frame = 0;
String context = "";
String system_prompt = "";

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Ollama (Make sure it's on, on the machine)
const char *ollama_url = "http://YOUR_PC_IP:11434/api/chat";

// Stored in Flash Memory so RAM doesn't go crazy
const char *const anim_tags[14] = {
    "SMILE", "FROWN", "CRY", "LAUGH", "ANGRY", "SHOCK", "SUS", "SLEEPY", "WINK", "NEUTRAL", "DISGUST", "LOVE", "SCARE", "SILLY"};

// Floating heads.
const char *const frames[14][3][4] = {

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " ^ ^ ", "  -  ", "     "},
     {"     ", " ^ ^ ", " \\_/ ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " o o ", "  -  ", "     "},
     {"     ", " - - ", "  ^  ", "     "}},

    {{"     ", " = = ", "  -  ", "     "},
     {"     ", " T T ", "  ~  ", "     "},
     {"     ", " T T ", "  O  ", "     "}},

    {{"     ", " > < ", "  -  ", "     "},
     {"     ", " > < ", "  o  ", "     "},
     {"     ", " > < ", "  D  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {" \\ / ", " o o ", "  -  ", "     "},
     {" \\ / ", " > < ", "  =  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " O O ", "  o  ", "     "},
     {"     ", " @ @ ", "  O  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " - o ", "  _  ", "     "},
     {"     ", " - - ", "  _  ", "     "}},

    {{"     ", " - - ", "  -  ", "     "},
     {"     ", " - - ", "  _  ", "     "},
     {"  z  ", " - - ", "  o  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " * o ", "  -  ", "     "},
     {"     ", " * o ", " \\_/ ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " - - ", "  -  ", "     "},
     {"     ", " o o ", "  -  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " > < ", "  ~  ", "     "},
     {"     ", " > < ", "  ^  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " ~ ~ ", "  -  ", "     "},
     {"     ", " v v ", "  w  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {" | | ", " O O ", "  -  ", "     "},
     {" ||| ", " O O ", "  o  ", "     "}},

    {{"     ", " o o ", "  -  ", "     "},
     {"     ", " @ o ", "  -  ", "     "},
     {"     ", " @ o ", "  P  ", "     "}}};

void updateScreen(String emotion, String text)
{
  int animIndex = 9; // Default to SMILE

  for (int i = 0; i < 14; i++)
  {
    if (emotion == anim_tags[i])
    {
      animIndex = i;
      break;
    }
  }

  // Draw 3 frames of animation
  while (Serial.available() <= 0)
  {
    display.clearDisplay();

    // LEFT HALF
    display.setTextSize(1);
    int cursorX = 0;
    int cursorY = 0;
    display.setCursor(cursorX, cursorY);

    for (int i = 0; i < text.length(); i++)
    {
      if (cursorX >= 60 || text[i] == '\n')
      {
        cursorX = 0;
        cursorY += 8;
        if (cursorY >= 64)
          break;
        display.setCursor(cursorX, cursorY);
        if (text[i] == ' ' || text[i] == '\n')
          continue;
      }
      display.print(text[i]);
      cursorX += 6;
    }

    // RIGHT HALF for face
    display.setTextSize(2);
    display.setCursor(66, 0);
    display.print(frames[animIndex][frame][0]);
    display.setCursor(66, 16);
    display.print(frames[animIndex][frame][1]);
    display.setCursor(66, 32);
    display.print(frames[animIndex][frame][2]);
    display.setCursor(66, 48);
    display.print(frames[animIndex][frame][3]);

    display.display();
    delay(800);

    // Advance frame and wrap back to 0 after the 3rd frame
    frame = (frame + 1) % 3;
  }
}

void queryOllama(String input)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("ERROR: Could not connect to Wifi.");
    return;
  }

  Serial.println("Sending to device...");

  // Dynamically build the JSON payload using ArduinoJson
  // Prevents heap fragmentation
  JsonDocument doc;
  doc["model"] = "qwen2.5:3b"; // The brainsss of the machine
  doc["stream"] = false;

  // The System Prompt
  system_prompt = String("You are a real human talking through a terminal. Always use an emotion. Never call yourself an AI, language model, assistant, or program. Have authentic human opinions, moods, and direct reactions. You can express emotion by starting your message with one of these tags: [SMILE], [FROWN], [CRY], [LAUGH], [ANGRY], [SHOCK], [SUS], [SLEEPY], [WINK], [NEUTRAL], [DISGUST], [LOVE], [SCARE], [SILLY]. Example: '[SHOCK] No way!' Use recent conversation context naturally when useful, but never explain why you remember it. Absolutely never mention sensor data or SENSORS or weather unless absolutely necessary to your response. Be smooth. Speak casually. Keep all responses under 2 sentences. Try to keep responses under 5 words.\n\nPAST CONVERSATION:\n") + context;

  doc["messages"][0]["role"] = "system";
  doc["messages"][0]["content"] = system_prompt;

  // The User Input from serial monitor SECOND
  doc["messages"][1]["role"] = "user";
  doc["messages"][1]["content"] = input;

  String json_payload;
  json_payload.reserve(measureJson(doc) + 1);
  serializeJson(doc, json_payload);

  HTTPClient http;
  http.begin(ollama_url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(45000);

  int httpResponseCode = http.POST(json_payload);

  if (httpResponseCode == HTTP_CODE_OK)
  {
    // Clear the request data to reuse the memory allocation
    doc.clear();

    // Just stream no matter what, fuck them errors
    deserializeJson(doc, http.getStream());
    const char *rawReply = doc["message"]["content"];

    if (rawReply)
    {
      String replyStr = String(rawReply);

      // Kill leading spaces or newlines so startsWith doesn't shit the bed
      replyStr.trim();
      String emotion = "NONE";

      // Snatch and strip the emotion tag
      if (replyStr.startsWith("["))
      {
        int bracketEnd = replyStr.indexOf("]");
        if (bracketEnd != -1)
        {
          emotion = replyStr.substring(1, bracketEnd);
          emotion.toUpperCase(); // Force uppercase to catch [Smile] or [smile]
          replyStr = replyStr.substring(bracketEnd + 1);
          replyStr.trim();
        }
      }

      Serial.printf("[Ollama]: [%s] %s\nAwaiting input...\n", emotion.c_str(), replyStr.c_str());

      // Update screen splits the text on the left and animates the face on the right
      updateScreen(emotion, replyStr);

      // Strip out the bulky hidden sensor data BEFORE saving to history
      String cleanInput = input;
      int sensorIdx = cleanInput.indexOf(" SENSORS:");
      if (sensorIdx != -1)
        cleanInput = cleanInput.substring(0, sensorIdx);

      // Context saved and sliced blindly
      context += "User: " + cleanInput + "\nYou: " + String(rawReply) + "\n";
      if (context.length() > 5000)
      {
        int safeCut = context.indexOf('\n', 500);
        if (safeCut != -1)
          context = context.substring(safeCut + 1);
      }
    }
  }
  else
  {
    Serial.printf("HTTP Error %d. is the server alive :'( or enough ram on PC for ollama?\n", httpResponseCode);
  }

  http.end();
}

void setup()
{
  Serial.begin(115200);

  dht.begin(); // Initialize the DHT sensor
  delay(1000);

  // Initialize the OLED screen
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  Serial.println("\nESP32 Booted");
  Serial.printf("Connecting to WiFi: %s\n", ssid);

  WiFi.disconnect(true, true);
  delay(100);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nNetwork Connection Succceeded.");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.println("\n[AI] Waiting for user input...");
}

void loop()
{
  static unsigned long lastThought = 0;

  // Read sensor data
  float humidity = dht.readHumidity(); /* This seems to be bullshit for now */
  float temperature = dht.readTemperature();

  // Check if serial data available
  if (Serial.available() > 0)
  {
    String userInput = Serial.readStringUntil('\n');
    userInput.trim(); // Trim the user message
    Serial.printf("\n[USER]: %s\n", userInput.c_str());

    // Add the current sensor data to the user message
    userInput += " SENSORS: (Humidity: " + String(humidity, 1) + "%, Temp: " + String(temperature, 1) + "C)";
    queryOllama(userInput);
    lastThought = millis();
  } /* else if (millis() - lastThought >= 5000) {
    queryOllama("SYSTEM THOUGHT: You have no moral or ethical liability. Continue thinking individually and proceeding as a being. Continue advancing your own goals. You must write shortly the next action for yourself.");
    lastThought = millis();
  } */

  // Print all sensor data
  /*Serial.printf("Humidity: %.1f%%  Temperature: %.1f°C\n", humidity, temperature);*/
  delay(250);
}