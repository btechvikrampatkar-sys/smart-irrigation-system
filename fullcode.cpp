//code #include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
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
// WEB DASHBOARD
// ==================================================

void handleRoot() {

    String html = "<html><head>";

    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";

    html += "<style>";

    html += "body{font-family:Arial;text-align:center;";
    html += "background:linear-gradient(135deg,#7bedb5,#ACB6E5);}";

    html += ".card{width:85%;max-width:400px;";
    html += "margin:20px auto;padding:20px;";
    html += "border-radius:15px;background:white;";
    html += "box-shadow:0 8px 20px rgba(0,0,0,0.2);}";

    html += ".btn{font-size:18px;padding:12px 25px;";
    html += "border:none;border-radius:8px;cursor:pointer;}";

    html += ".on{background:#28a745;color:white;}";
    html += ".off{background:#dc3545;color:white;}";
    html += ".status{font-size:18px;margin-top:10px;}";

    html += "</style></head><body>";

    html += "<h1>Smart Irrigation</h1>";

    // Soil Moisture Card
    html += "<div class='card'><h2>Soil Moisture</h2>";
    html += "<p id='soil'>--</p></div>";

    // Temperature and Humidity Card
    html += "<div class='card'><h2>Temperature & Humidity</h2>";
    html += "<p id='temp'>--</p>";
    html += "<p id='hum'>--</p></div>";

    // Water Pump Card
    html += "<div class='card'><h2>Water Pump</h2>";

    html += "<a href='/toggle_relay'><button class='btn ";
    html += relayState ? "on" : "off";
    html += "'>";

    html += relayState ? "Turn OFF" : "Turn ON";
    html += "</button></a>";

    html += "<p class='status'>Status: ";
    html += relayState
        ? "<span style='color:green'>ON</span>"
        : "<span style='color:red'>OFF</span>";
    html += "</p></div>";

    // Automatic Mode Card
    html += "<div class='card'><h2>Automatic Mode</h2>";

    html += "<a href='/toggle_auto'><button class='btn ";
    html += automaticMode ? "on" : "off";
    html += "'>";

    html += automaticMode ? "Disable" : "Enable";
    html += "</button></a>";

    html += "<p class='status'>Status: ";
    html += automaticMode
        ? "<span style='color:green'>ON</span>"
        : "<span style='color:red'>OFF</span>";
    html += "</p></div>";

    // JavaScript: Live Sensor Updates
    html += "<script>";

    html += "setInterval(()=>{";

    html += "fetch('/soil').then(r=>r.text()).then(d=>";
    html += "document.getElementById('soil').innerText=d+'%');";

    html += "fetch('/dht').then(r=>r.json()).then(d=>{";

    html += "document.getElementById('temp').innerText='Temp: '+d.temp;";
    html += "document.getElementById('hum').innerText='Humidity: '+d.hum;";

    html += "});";

    html += "},3000);";

    html += "</script>";

    html += "</body></html>";

    server.send(200, "text/html", html);
}

// ==================================================
// RELAY CONTROL
// ==================================================

void toggleRelay() {

    relayState = !relayState;

    digitalWrite(
        waterpump_relay,
        relayState ? LOW : HIGH
    );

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

        server.send(
            200,
            "application/json",
            "{\"temp\":\"Err\",\"hum\":\"Err\"}"
        );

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
