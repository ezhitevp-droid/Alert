
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <DHT.h>

// Wi-Fi settings
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Telegram credentials
String botToken = "YOUR_BOT_TOKEN";
String chatID = "YOUR_CHAT_ID";

// DHT22 settings
#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Alert settings
const float TEMP_THRESHOLD = 35.0;
const unsigned long COOLDOWN = 60000;

unsigned long lastAlertTime = 0;
bool alertSent = false;

void connectWiFi() {
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

void sendTelegramMessage(String message) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected!");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure(); // Demonstration only

  HTTPClient https;

  String url = "https://api.telegram.org/bot" +
               botToken +
               "/sendMessage?chat_id=" +
               chatID +
               "&text=" + message;

  if (https.begin(client, url)) {
    int httpCode = https.GET();

    Serial.print("Telegram response: ");
    Serial.println(httpCode);

    if (httpCode > 0) {
      Serial.println(https.getString());
    }

    https.end();
  }
}

void setup() {
  Serial.begin(115200);

  dht.begin();
  connectWiFi();

  Serial.println("Temperature Alert System Started!");
}

void loop() {
  float temperature = dht.readTemperature();

  if (isnan(temperature)) {
    Serial.println("DHT22 reading failed!");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  unsigned long currentTime = millis();

  if (temperature > TEMP_THRESHOLD) {

    if (!alertSent ||
        currentTime - lastAlertTime >= COOLDOWN) {

      String message =
        "ALERT:%20Temperature%20is%20" +
        String(temperature, 1) +
        "%20C.%20Threshold%20exceeded!";

      sendTelegramMessage(message);

      lastAlertTime = currentTime;
      alertSent = true;

      Serial.println("Alert notification sent!");
    }
    else {
      Serial.println("Cooldown active. No new alert.");
    }

  } else {
    alertSent = false;
    Serial.println("Temperature is normal.");
  }

  delay(2000);
}
