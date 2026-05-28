#include "config.h"

WebServer server(80);

// STATE
int plantClass = 0;
String plantName = "rau_den";
bool autoMode = true;

// PROFILE
PlantProfile plants[2] = {
  {"rau_den", 2600, 3200},
  {"mong_toi", 2800, 3500}
};

// ===== AI =====
void handleAI() {
  if (server.hasArg("class")) {
    int cls = server.arg("class").toInt();
    if (cls >= 0 && cls < 2) {
      plantClass = cls;
      plantName = plants[plantClass].name;
    }
  }
  server.send(200, "text/plain", "OK");
}

// ===== CONTROL =====
void handleControl() {

  if (server.hasArg("mode")) {
    String m = server.arg("mode");

    if (m == "auto") {
      autoMode = true;
    } 
    else if (m == "manual") {
      autoMode = false;

      // tắt hết
      digitalWrite(RELAY1, RELAY_OFF);
      digitalWrite(RELAY2, RELAY_OFF);
      lightState = false;
    }
  }

  // manual control
  if (!autoMode) {

    if (server.hasArg("pump")) {
      digitalWrite(RELAY1, server.arg("pump") == "on" ? RELAY_ON : RELAY_OFF);
    }

    if (server.hasArg("light")) {
      lightState = (server.arg("light") == "on");
      digitalWrite(RELAY2, lightState ? RELAY_ON : RELAY_OFF);
    }
  }

  server.send(200, "text/plain", "OK");
}

// ===== DATA =====
void handleData() {
  int soil = readSoil();

  String json = "{";
  json += "\"plant\":\"" + plantName + "\",";
  json += "\"soil\":" + String(soil) + ",";
  json += "\"pump\":\"" + String(digitalRead(RELAY1) ? "ON" : "OFF") + "\",";
  json += "\"light\":\"" + String(lightState ? "ON" : "OFF") + "\",";
  json += "\"mode\":\"" + String(autoMode ? "AUTO" : "MANUAL") + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

// ===== WEB =====
void handleRoot() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body { font-family: Arial; text-align: center; }
button { padding: 15px; margin: 5px; font-size: 18px; }
</style>
</head>
<body>

<h2>ESP32 Smart Farm</h2>

<p id="status">Loading...</p>

<button onclick="setMode('auto')">AUTO</button>
<button onclick="setMode('manual')">MANUAL</button>

<br><br>

<button onclick="control('pump','on')">Pump ON</button>
<button onclick="control('pump','off')">Pump OFF</button>

<br><br>

<button onclick="control('light','on')">Light ON</button>
<button onclick="control('light','off')">Light OFF</button>

<script>
function update() {
  fetch('/data')
  .then(r => r.json())
  .then(d => {
    document.getElementById('status').innerHTML =
      "Plant: " + d.plant +
      "<br>Soil: " + d.soil +
      "<br>Pump: " + d.pump +
      "<br>Light: " + d.light +
      "<br>Mode: " + d.mode;
  });
}

function setMode(m) {
  fetch('/control?mode=' + m);
}

function control(dev, val) {
  fetch('/control?' + dev + '=' + val);
}

setInterval(update, 1000);
</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void initServer() {
  server.on("/", handleRoot);
  server.on("/ai", handleAI);
  server.on("/data", handleData);
  server.on("/control", handleControl);
  server.begin();
}