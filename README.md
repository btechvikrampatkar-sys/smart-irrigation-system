🌱 Smart Irrigation System using ESP8266

I recently built a Smart Irrigation System that automates watering based on soil conditions and provides real-time monitoring through a web interface.

🔧 Components Used:
* ESP8266 NodeMCU (WiFi-enabled microcontroller)
* Soil Moisture Sensor (analog output)
* DHT11 Sensor (temperature & humidity)
* Relay Module
* DC Water Pump
* Breadboard, jumper wires, and power supply

⚙️ Working Principle:

The ESP8266 acts as the central controller and performs three main tasks:

1️⃣ Data Acquisition

* Soil moisture is read via the analog pin (A0)
* Temperature and humidity are read using the DHT11 sensor

2️⃣ Decision Making

* If soil moisture falls below a threshold → pump turns ON
* If moisture rises above a threshold → pump turns OFF
* Automatic mode can be toggled via the web interface

3️⃣ Web Server Interface

* ESP8266 hosts a local web server
* Displays real-time data:

  * Soil moisture (%)
  * Temperature & humidity
  * Pump status
  * Automatic mode status
* Allows manual control of the pump


🧠 Code Overview:

* `setup()`
  Initializes WiFi, sensors, relay, and web server routes

* `loop()`
  Handles client requests and executes automatic irrigation logic

* `handleRoot()`
  Generates the HTML dashboard dynamically

* `/soil` route
  Sends soil moisture value to frontend

* `/dht` route
  Sends temperature and humidity data in JSON format

* `/toggle_relay` & `/toggle_auto`
  Control pump and automation mode


💡 Key Concept:

The project combines:

* Embedded C++ (Arduino framework)
* Networking (HTTP server on ESP8266)
* Sensor interfacing
* Real-time monitoring


🌍 This kind of system can be extended for:

* Smart farming
* Home gardening automation
* Water conservation systems

I would like to sincerely thank my guide Professor Rajeev Srivastava Sir for the guidance and my dear seniors Arshad Khan sir and Saransh Meena sir for the help in the project. 

Excited to keep exploring IoT and automation 🚀

Learn more at: 
https://lnkd.in/gyR_aw6f

Built using Arduino ecosystem, ESP8266 by Espressif Systems, DHT libraries from Adafruit Industries.

#IoT #ESP8266 #EmbeddedSystems #SmartIrrigation #Automation #Engineering
