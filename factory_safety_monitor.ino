#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ── 1. Put your Wi-Fi name and password here (2.4 GHz) ──
const char* ssid                 = "YOUR_WIFI_NAME";
const char* password             = "YOUR_WIFI_PASSWORD";

// ── 2. Your ThingSpeak Write API Key ──
const char* THINGSPEAK_WRITE_KEY = "YOUR_THINGSPEAK_WRITE_KEY";

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define MQ2_PIN     34
#define DHT_PIN     4
#define PIR_PIN     27
#define BUZZER_PIN  26
#define DHT_TYPE    DHT11

// Calibrated from clean-air baseline (~580-595)
#define MQ2_THRESHOLD 1100

DHT dht(DHT_PIN, DHT_TYPE);

unsigned long lastReadTime  = 0;
unsigned long lastCloudTime = 0;
const unsigned long READ_INTERVAL  = 1000;   // OLED & buzzer update: 1 sec
const unsigned long CLOUD_INTERVAL = 15000;  // ThingSpeak free limit: 15 sec

int mq2Value = 0;
float temp = 0.0;
float hum = 0.0;
bool motionDetected = false;
bool gasAlert = false;

void sendToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  String url = "http://api.thingspeak.com/update?api_key=" + String(THINGSPEAK_WRITE_KEY)
             + "&field1=" + String(mq2Value)
             + "&field2=" + String(temp, 1)
             + "&field3=" + String(hum, 1)
             + "&field4=" + String(motionDetected ? 1 : 0);

  http.begin(url);
  int httpCode = http.GET();
  if (httpCode > 0) {
    String response = http.getString();
    Serial.printf("ThingSpeak HTTP %d | Entry ID: %s\n", httpCode, response.c_str());
  } else {
    Serial.printf("ThingSpeak failed: %s\n", http.errorToString(httpCode).c_str());
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 OLED not found!");
    while (true);
  }
  dht.begin();

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println("Connecting Wi-Fi...");
  display.display();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(200);
  WiFi.begin(ssid, password);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    attempts++;
    if (attempts % 10 == 0) {
      Serial.printf("\nStatus code: %d\n", WiFi.status());
    }
  }
  Serial.println("\nWi-Fi Connected!");
}

void loop() {
  unsigned long now = millis();

  // Local read + OLED + Buzzer every 1 second
  if (now - lastReadTime >= READ_INTERVAL) {
    lastReadTime = now;

    mq2Value = analogRead(MQ2_PIN);
    float newTemp = dht.readTemperature();
    float newHum = dht.readHumidity();
    if (!isnan(newTemp)) temp = newTemp;
    if (!isnan(newHum)) hum = newHum;
    motionDetected = (digitalRead(PIR_PIN) == HIGH);

    gasAlert = (mq2Value >= MQ2_THRESHOLD);
    digitalWrite(BUZZER_PIN, gasAlert ? HIGH : LOW);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.print("SAFETY MONITOR");
    display.setCursor(92, 0);
    display.print(gasAlert ? "ALERT!" : "SAFE");
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    display.setCursor(0, 16);
    display.print("GAS (MQ2): ");
    display.print(mq2Value);

    display.setCursor(0, 30);
    display.print("TEMP: ");
    display.print(temp, 1);
    display.print("C  H:");
    display.print(hum, 0);
    display.print("%");

    display.setCursor(0, 44);
    display.print("MOTION: ");
    display.print(motionDetected ? "DETECTED" : "NONE");

    if (gasAlert) {
      display.fillRect(0, 54, 128, 10, SSD1306_WHITE);
      display.setTextColor(SSD1306_BLACK);
      display.setCursor(16, 55);
      display.print("!! GAS DETECTED !!");
    } else {
      display.drawLine(0, 54, 128, 54, SSD1306_WHITE);
      display.setCursor(18, 56);
      display.print("ThingSpeak: LIVE");
    }
    display.display();
  }

  // Send to ThingSpeak every 15 seconds (free tier rate limit)
  if (now - lastCloudTime >= CLOUD_INTERVAL) {
    lastCloudTime = now;
    sendToThingSpeak();
  }
}