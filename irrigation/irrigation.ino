#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>
#include <DHT.h>

// ==================================================
// WiFi Configuration
// ==================================================

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// ==================================================
// Pin Configuration
// ==================================================

#define soil_moisture_sensor A0
#define waterpump_relay D3
#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
ESP8266WebServer server(80);

// ==================================================
// States
// ==================================================

bool relayState = false;
bool automaticMode = false;

// ==================================================
// Setup
// ==================================================

void setup() {
    Serial.begin(115200);
    Serial.println("\nBOOTED");

    LittleFS.begin();

    pinMode(waterpump_relay, OUTPUT);
    digitalWrite(waterpump_relay, HIGH);

    dht.begin();

    WiFi.begin(ssid, password);
    Serial.print("Connecting");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nConnected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    // Routes
    server.on("/", handleRoot);
    server.on("/toggle_relay", toggleRelay);
    server.on("/toggle_auto", toggleAutoMode);
    server.on("/soil", sendSoilMoisture);
    server.on("/dht", sendDHTData);
    server.serveStatic("/style.css", LittleFS, "/style.css");
    server.serveStatic("/script.js", LittleFS, "/script.js");

    server.begin();
}

// ==================================================
// Main Loop
// ==================================================

void loop() {
    server.handleClient();

    // WiFi Reconnection
    if (WiFi.status() != WL_CONNECTED) {
        WiFi.begin(ssid, password);
    }

    // Automatic Mode
    if (automaticMode) {
        int soil = getSoilMoistureValue();

        if (soil < 30 && !relayState) {
            relayState = true;
            digitalWrite(waterpump_relay, LOW);
        }

        if (soil > 60 && relayState) {
            relayState = false;
            digitalWrite(waterpump_relay, HIGH);
        }
    }

    delay(50);
}

// ==================================================
// Load file from flash and fill placeholders
// ==================================================

String loadFile(const char* path) {
    File f = LittleFS.open(path, "r");
    if (!f) return "";
    String content = f.readString();
    f.close();
    return content;
}

void handleRoot() {
    String html = loadFile("/index.html");

    html.replace("%RELAY_CLASS%",  relayState ? "on" : "off");
    html.replace("%RELAY_BTN%",    relayState ? "Turn OFF" : "Turn ON");
    html.replace("%RELAY_STATUS%", relayState
        ? "<span style='color:green'>ON</span>"
        : "<span style='color:red'>OFF</span>");

    html.replace("%AUTO_CLASS%",   automaticMode ? "on" : "off");
    html.replace("%AUTO_BTN%",     automaticMode ? "Disable" : "Enable");
    html.replace("%AUTO_STATUS%",  automaticMode
        ? "<span style='color:green'>ON</span>"
        : "<span style='color:red'>OFF</span>");

    server.send(200, "text/html", html);
}

// ==================================================
// RELAY CONTROL
// ==================================================

void toggleRelay() {
    relayState = !relayState;
    digitalWrite(waterpump_relay, relayState ? LOW : HIGH);

    server.sendHeader("Location", "/");
    server.send(303);
}

// ==================================================
// AUTOMATIC MODE CONTROL
// ==================================================

void toggleAutoMode() {
    automaticMode = !automaticMode;

    server.sendHeader("Location", "/");
    server.send(303);
}

// ==================================================
// SOIL MOISTURE
// ==================================================

void sendSoilMoisture() {
    int value = getSoilMoistureValue();
    Serial.println(value);
    server.send(200, "text/plain", String(value));
}

// ==================================================
// DHT11 SENSOR
// ==================================================

void sendDHTData() {
    delay(2000);

    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    if (isnan(temp) || isnan(hum)) {
        Serial.println("DHT ERROR");
        server.send(200, "application/json",
                    "{\"temp\":\"Err\",\"hum\":\"Err\"}");
        return;
    }

    String json = "{\"temp\":\"" + String(temp) +
                  "\",\"hum\":\"" + String(hum) + "\"}";

    server.send(200, "application/json", json);
}

// ==================================================
// SENSOR
// ==================================================

int getSoilMoistureValue() {
    int raw = analogRead(soil_moisture_sensor);

    int rawDry = 1023;
    int rawWet = 400;

    int percent = map(raw, rawDry, rawWet, 0, 100);
    return constrain(percent, 0, 100);
}
