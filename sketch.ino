
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi credentials
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT broker
const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;

const char* topic = "akalya/level3/esp32/ldr";

// LDR sensor
const int LDR_PIN = 34;

// Network clients
WiFiClient espClient;
PubSubClient mqtt(espClient);

// Offline buffer
const int BUFFER_SIZE = 20;
int readings[BUFFER_SIZE];

int head = 0;
int tail = 0;
int count = 0;

unsigned long lastReading = 0;
unsigned long lastReconnect = 0;

const unsigned long readingInterval = 5000;
const unsigned long reconnectInterval = 15000;

// Add readings to offline buffer
void addToBuffer(int value) {
  if (count == BUFFER_SIZE) {
    Serial.println("Buffer full. Oldest reading removed.");
    head = (head + 1) % BUFFER_SIZE;
    count--;
  }

  readings[tail] = value;
  tail = (tail + 1) % BUFFER_SIZE;
  count++;

  Serial.print("Buffered readings: ");
  Serial.println(count);
}

// Connect to WiFi
void connectWiFi() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting to WiFi...");
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password, 6);
  }
}

// Connect to MQTT
void reconnectMQTT() {
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) {
    Serial.println("Connecting to MQTT...");

    String clientId = "ESP32-Akalya-";
    clientId += String(random(0xffff), HEX);

    if (mqtt.connect(clientId.c_str())) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.print("MQTT failed: ");
      Serial.println(mqtt.state());
    }
  }
}

// Publish buffered readings
void publishReadings() {
  if (mqtt.connected() && count > 0) {
    int value = readings[head];

    char payload[60];
    snprintf(payload, sizeof(payload), "{\"ldr\":%d}", value);

    if (mqtt.publish(topic, payload)) {
      Serial.print("Published: ");
      Serial.println(payload);

      head = (head + 1) % BUFFER_SIZE;
      count--;
    } else {
      Serial.println("Publish failed. Retrying later.");
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);

  mqtt.setServer(mqttServer, mqttPort);

  Serial.println("ESP32 IoT Monitoring System");

  connectWiFi();
}

void loop() {
  mqtt.loop();

  // WiFi and MQTT reconnection
  if (millis() - lastReconnect >= reconnectInterval) {
    lastReconnect = millis();

    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi disconnected!");
      connectWiFi();
    } else if (!mqtt.connected()) {
      reconnectMQTT();
    }
  }

  // Read LDR every 5 seconds
  if (millis() - lastReading >= readingInterval) {
    lastReading = millis();

    int sensorValue = analogRead(LDR_PIN);

    Serial.print("LDR Reading: ");
    Serial.println(sensorValue);

    addToBuffer(sensorValue);
  }

  // Publish pending readings
  publishReadings();
}
