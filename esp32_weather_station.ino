#include <WiFi.h>
#include <WebServer.h>
#include <PubSubClient.h>
#include <DHT.h>

// Wi-Fi (2.4 GHz only)
const char *ssid = "YOUR_WIFI_NAME";
const char *pass = "YOUR_WIFI_PASSWORD";

// MQTT
const char *mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;
const char *client_id   = "esp32-weather-station-pelumi";
const char *topic_temp  = "pelumi/weather/temperature";
const char *topic_hum   = "pelumi/weather/humidity";

DHT dht(4, DHT11);
WebServer server(80);
WiFiClient wifi_client;
PubSubClient mqtt(wifi_client);

float temp = NAN;
float hum  = NAN;
unsigned long last_read = 0;
unsigned long last_mqtt_try = 0;

void handleRoot() {
  String page = "<html><head><meta http-equiv='refresh' content='2'></head><body>";
  page += "<h1>Weather Station</h1>";
  page += "<p>Temperature: " + String(temp, 0) + " C</p>";
  page += "<p>Humidity: " + String(hum, 0) + " %</p>";
  page += "</body></html>";
  server.send(200, "text/html", page);
}

void reconnectMqtt() {
  if (millis() - last_mqtt_try < 5000) {
    return;
  }
  last_mqtt_try = millis();

  Serial.print("Connecting to MQTT... ");
  if (mqtt.connect(client_id)) {
    Serial.println("connected");
  } else {
    Serial.print("failed, state = ");
    Serial.println(mqtt.state());
  }
}

void publish_reading(void) {
  char payload[8];

  snprintf(payload, sizeof(payload), "%.0f", temp);
  mqtt.publish(topic_temp, payload, true);

  snprintf(payload, sizeof(payload), "%.0f", hum);
  mqtt.publish(topic_hum, payload, true);
}

void setup(void) {
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();

  mqtt.setServer(mqtt_server, mqtt_port);
}

void loop(void) {
  server.handleClient();

  if (!mqtt.connected()) {
    reconnectMqtt();
  }
  mqtt.loop();

  if (millis() - last_read >= 2000) {
    last_read = millis();

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      Serial.println("DHT11 read failed");
      return;
    }

    temp = t;
    hum = h;
    Serial.printf("T: %.0f C  H: %.0f %%\n", temp, hum);

    if (mqtt.connected()) {
      publish_reading();
    }
  }
}
