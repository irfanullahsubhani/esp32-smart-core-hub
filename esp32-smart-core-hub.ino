/*
  ESP32 Smart Core Hub
  Features:
    - Wi-Fi hosted web dashboard
    - Control two LEDs (GPIO 2 and GPIO 4)
    - Read HC-SR04 ultrasonic distance (TRIG GPIO 5, ECHO GPIO 18)

  IMPORTANT:
    1. Replace WIFI_SSID and WIFI_PASSWORD before uploading.
    2. Use a voltage divider on HC-SR04 ECHO: the sensor may output 5V,
       while ESP32 GPIOs are 3.3V only.
    3. Confirm your ESP32-S3 board exposes these GPIO numbers.
*/

#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

constexpr uint8_t LED1_PIN = 2;
constexpr uint8_t LED2_PIN = 4;
constexpr uint8_t TRIG_PIN = 5;
constexpr uint8_t ECHO_PIN = 18;

WebServer server(80);

bool led1State = false;
bool led2State = false;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout avoids blocking for too long if no echo is received.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) return -1.0f;

  return (duration * 0.0343f) / 2.0f;
}

String makePage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Core Hub</title>
<style>
:root{color-scheme:dark;--bg:#080d18;--panel:#111b2d;--line:#263752;--cyan:#38d9ff;--text:#eaf4ff;--muted:#9bb0c9}
*{box-sizing:border-box}
body{margin:0;padding:24px;font-family:Arial,sans-serif;background:radial-gradient(circle at top,#142b48,var(--bg) 55%);color:var(--text)}
main{max-width:850px;margin:auto}
header{text-align:center;margin:18px 0 28px}
h1{margin:0;color:var(--cyan);letter-spacing:1px}
header p{color:var(--muted)}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(230px,1fr));gap:16px}
.card{background:var(--panel);border:1px solid var(--line);border-radius:16px;padding:22px;box-shadow:0 10px 30px #0005}
h2{font-size:18px;margin-top:0}
.status{font-size:14px;color:var(--muted);margin:12px 0}
.value{font-size:34px;font-weight:bold;color:var(--cyan);margin:12px 0}
button{border:0;border-radius:10px;padding:12px 18px;margin:5px 5px 0 0;font-weight:bold;cursor:pointer;background:var(--cyan);color:#06111d}
button.off{background:#34445b;color:white}
footer{text-align:center;color:var(--muted);font-size:12px;margin:25px 0}
</style>
</head>
<body>
<main>
<header><h1>SMART CORE HUB</h1><p>ESP32-S3 Wi-Fi Control Dashboard</p></header>
<div class="grid">
<section class="card">
<h2>LED 1 · GPIO 2</h2><div class="status" id="led1Status">Loading...</div>
<button onclick="setLed(1,1)">ON</button><button class="off" onclick="setLed(1,0)">OFF</button>
</section>
<section class="card">
<h2>LED 2 · GPIO 4</h2><div class="status" id="led2Status">Loading...</div>
<button onclick="setLed(2,1)">ON</button><button class="off" onclick="setLed(2,0)">OFF</button>
</section>
<section class="card">
<h2>Ultrasonic Distance</h2><div class="value" id="distance">-- cm</div>
<div class="status">HC-SR04 · Automatic refresh</div>
</section>
</div>
<footer>Smart Core Hub · ESP32 local network dashboard</footer>
</main>
<script>
async function setLed(number,state){
  try{
    const response=await fetch(`/led?number=${number}&state=${state}`);
    if(!response.ok) throw new Error("Request failed");
    await refreshStatus();
  }catch(error){console.error(error);}
}
async function refreshStatus(){
  try{
    const response=await fetch('/status');
    const data=await response.json();
    document.getElementById('led1Status').textContent=data.led1?'Status: ON':'Status: OFF';
    document.getElementById('led2Status').textContent=data.led2?'Status: ON':'Status: OFF';
    document.getElementById('distance').textContent=data.distance<0?'No echo':data.distance.toFixed(1)+' cm';
  }catch(error){console.error(error);}
}
refreshStatus();
setInterval(refreshStatus,1000);
</script>
</body>
</html>
)rawliteral";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", makePage());
}

void handleLed() {
  if (!server.hasArg("number") || !server.hasArg("state")) {
    server.send(400, "text/plain", "Missing number or state");
    return;
  }

  int number = server.arg("number").toInt();
  bool state = server.arg("state").toInt() == 1;

  if (number == 1) {
    led1State = state;
    digitalWrite(LED1_PIN, led1State ? HIGH : LOW);
  } else if (number == 2) {
    led2State = state;
    digitalWrite(LED2_PIN, led2State ? HIGH : LOW);
  } else {
    server.send(400, "text/plain", "Invalid LED number");
    return;
  }

  server.send(200, "text/plain", "OK");
}

void handleStatus() {
  float distance = readDistanceCm();
  String json = "{\"led1\":";
  json += led1State ? "true" : "false";
  json += ",\"led2\":";
  json += led2State ? "true" : "false";
  json += ",\"distance\":";
  json += String(distance, 1);
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  digitalWrite(TRIG_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");
  Serial.print("Dashboard URL: http://");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/led", HTTP_GET, handleLed);
  server.on("/status", HTTP_GET, handleStatus);
  server.begin();

  Serial.println("Web server started.");
}

void loop() {
  server.handleClient();
}
