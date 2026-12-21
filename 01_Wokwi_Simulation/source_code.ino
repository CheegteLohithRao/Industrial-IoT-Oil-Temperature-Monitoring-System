
#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "ca.h"
#include <PubSubClient.h>

// ---------------- PIN CONFIGURATION ----------------

#define ONE_WIRE_BUS 4

#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 27

// ---------------- SENSOR CONFIGURATION ----------------

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);

// ---------------- WIFI CONFIGURATION ----------------

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ---------------- MQTT CONFIGURATION ----------------

const char* MQTT_SERVER =
  "USE_THE_SERVER_CHOOSEN_IN_EMQX_CLOUD";

const int MQTT_PORT = 8883;

const char* MQTT_USERNAME = "oil_monitor_esp32";

// Enter your NEW EMQX password locally
const char* MQTT_PASSWORD = "ENTER_THE_MQTT_PASSWORD";

const char* MQTT_CLIENT_ID =
  "oil_monitor_esp32_client";

// ---------------- MQTT TOPICS ----------------

const char* TOPIC_TEMPERATURE =
  "factory/oil-monitor/temperature";

const char* TOPIC_STATUS =
  "factory/oil-monitor/status";

const char* TOPIC_ALERTS =
  "factory/oil-monitor/alerts";

// Publish every 4 seconds
const unsigned long MQTT_PUBLISH_INTERVAL = 4000;

unsigned long lastPublishTime = 0;

// MQTT reconnection interval
const unsigned long MQTT_RECONNECT_INTERVAL = 5000;

unsigned long lastMqttReconnectAttempt = 0;
bool mqttConnectionAttempted = false;

// Prevent repeated identical alert messages
String lastAlertStatus = "";

// ---------------- TEMPERATURE VARIABLES ----------------

float previousTemperature = 0;
float riseRate = 0;

unsigned long previousTime = 0;

bool firstReading = true;

// ---------------- SENSOR FAULT VARIABLES ----------------

bool sensorFault = false;

unsigned long lastRecoveryAttempt = 0;

const unsigned long RECOVERY_INTERVAL = 5000;

// ---------------- WIFI CONNECTION ----------------

void connectWiFi() {

  Serial.print("Connecting to Wokwi WiFi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");

  }

  Serial.println();
  Serial.println("WiFi connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

}

// ---------------- MQTT CONNECTION ----------------

void connectMQTT() {

  if (mqttClient.connected()) {
    return;
  }

  unsigned long currentTime = millis();

  if (mqttConnectionAttempted &&
      currentTime - lastMqttReconnectAttempt <
      MQTT_RECONNECT_INTERVAL) {

    return;

  }

  lastMqttReconnectAttempt = currentTime;
  mqttConnectionAttempted = true;

  Serial.print("Connecting to EMQX Cloud...");

  if (mqttClient.connect(
        MQTT_CLIENT_ID,
        MQTT_USERNAME,
        MQTT_PASSWORD)) {

    Serial.println("MQTT connected!");

  }

  else {

    Serial.print("MQTT connection failed. State: ");
    Serial.println(mqttClient.state());

  }

}

// ---------------- MQTT PUBLISHING ----------------

void publishMQTT(
  float temperature,
  float riseRate,
  String status,
  bool rapidRise
) {

  if (!mqttClient.connected()) {
    return;
  }

  // Publish temperature

  char temperaturePayload[100];

  snprintf(
    temperaturePayload,
    sizeof(temperaturePayload),
    "{\"temperature\":%.2f}",
    temperature
  );

  bool temperaturePublished = mqttClient.publish(
    TOPIC_TEMPERATURE,
    temperaturePayload
  );

  // Publish system status

  char statusPayload[200];

  snprintf(
    statusPayload,
    sizeof(statusPayload),
    "{\"temperature\":%.2f,\"rise_rate\":%.2f,\"status\":\"%s\",\"rapid_rise\":%s}",
    temperature,
    riseRate,
    status.c_str(),
    rapidRise ? "true" : "false"
  );

  bool statusPublished = mqttClient.publish(
    TOPIC_STATUS,
    statusPayload
  );

  // Publish alerts only when the alert state changes

  bool alertActive = rapidRise || temperature >= 40;

  if (alertActive) {

    if (status != lastAlertStatus) {

      bool alertPublished = mqttClient.publish(
        TOPIC_ALERTS,
        statusPayload
      );

      if (alertPublished) {

        Serial.println("New MQTT alert published!");

        lastAlertStatus = status;

      }

    }

  }

  else {

    // Allow the same alert to be sent again
    // if the system returns to normal first.

    lastAlertStatus = "";

  }

  if (temperaturePublished && statusPublished) {

    Serial.println("MQTT temperature and status published.");

  }

  else {

    Serial.println("MQTT publishing failed.");

  }

}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  sensors.begin();

  // Use 12-bit DS18B20 resolution
  sensors.setResolution(12);

  // Configure secure TLS connection
  secureClient.setCACert(root_ca);

  // Configure MQTT broker
  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setKeepAlive(60);

  // Connect to WiFi
  connectWiFi();

  // Attempt initial MQTT connection
  connectMQTT();

  Serial.println("---------------------------");
  Serial.println("Industrial Oil Monitoring Started");
  Serial.println("Temperature Rise Detection Enabled");
  Serial.println("Sensor Fault Detection Enabled");
  Serial.println("MQTT Communication Enabled");
  Serial.println("---------------------------");

}

// ---------------- LED CONTROL ----------------

void turnOffAllLEDs() {

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

}

// ---------------- SENSOR RECOVERY ----------------

void recoverSensor() {

  unsigned long currentTime = millis();

  if (currentTime - lastRecoveryAttempt >=
      RECOVERY_INTERVAL) {

    lastRecoveryAttempt = currentTime;

    Serial.println("Attempting sensor recovery...");

    sensors.begin();
    sensors.requestTemperatures();

    float temperature = sensors.getTempCByIndex(0);

    if (temperature != DEVICE_DISCONNECTED_C &&
        temperature >= -55.0 &&
        temperature <= 125.0) {

      sensorFault = false;

      firstReading = true;
      riseRate = 0;

      Serial.println("Sensor reconnected successfully!");
      Serial.println("Temperature monitoring resumed.");

    }

    else {

      Serial.println("Sensor recovery unsuccessful.");

    }

  }

}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Maintain MQTT communication
  mqttClient.loop();

  // Attempt MQTT reconnection when required
  connectMQTT();

  // Read temperature
  sensors.requestTemperatures();

  float temperature = sensors.getTempCByIndex(0);

  // ---------------- SENSOR FAULT DETECTION ----------------

  if (temperature == DEVICE_DISCONNECTED_C ||
      temperature < -55.0 ||
      temperature > 125.0) {

    if (!sensorFault) {

      Serial.println("---------------------------");
      Serial.println("SENSOR FAULT DETECTED!");
      Serial.println("Temperature monitoring unavailable.");
      Serial.println("---------------------------");

    }

    sensorFault = true;

    turnOffAllLEDs();

    recoverSensor();

    delay(2000);

    return;

  }

  // ---------------- TEMPERATURE RECOVERY ----------------

  if (sensorFault) {

    sensorFault = false;

    firstReading = true;
    riseRate = 0;

    Serial.println("Sensor communication restored.");

  }

  // ---------------- TEMPERATURE RISE CALCULATION ----------------

  unsigned long currentTime = millis();

  if (firstReading) {

    previousTemperature = temperature;
    previousTime = currentTime;

    firstReading = false;

  }

  else if (currentTime - previousTime >= 10000) {

    float timeMinutes =
      (currentTime - previousTime) / 60000.0;

    riseRate =
      (temperature - previousTemperature) / timeMinutes;

    previousTemperature = temperature;
    previousTime = currentTime;

  }

  // ---------------- TEMPERATURE CLASSIFICATION ----------------

  String status;

  bool rapidRise = (riseRate >= 3.0);

  if (temperature >= 48) {

    status = "CRITICAL";

  }

  else if (temperature >= 45) {

    status = "HIGH";

  }

  else if (temperature >= 40) {

    status = "WARNING";

  }

  else if (temperature >= 35) {

    status = "ELEVATED";

  }

  else {

    status = "NORMAL";

  }

  if (rapidRise) {

    status += " - RAPID TEMPERATURE RISE";

  }

  // ---------------- LED CONTROL ----------------

  turnOffAllLEDs();

  if (temperature >= 45) {

    digitalWrite(RED_LED, HIGH);

  }

  else if (temperature >= 40 || rapidRise) {

    digitalWrite(YELLOW_LED, HIGH);

  }

  else {

    digitalWrite(GREEN_LED, HIGH);

  }

  // ---------------- SERIAL MONITOR ----------------

  Serial.println("---------------------------");

  Serial.print("Oil Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Temperature Rise Rate: ");
  Serial.print(riseRate);
  Serial.println(" C/min");

  Serial.print("System Status: ");
  Serial.println(status);

  Serial.println("Sensor Status: CONNECTED");

  Serial.print("MQTT Status: ");
  Serial.println(
    mqttClient.connected() ? "CONNECTED" : "DISCONNECTED"
  );

  Serial.println("---------------------------");

  // ---------------- MQTT PUBLISHING ----------------

  if (millis() - lastPublishTime >=
      MQTT_PUBLISH_INTERVAL) {

    lastPublishTime = millis();

    publishMQTT(
      temperature,
      riseRate,
      status,
      rapidRise
    );

  }

  delay(2000);

}
