#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "MARK I";
const char* password = "marki1234";

WebServer server(80);

#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 32

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}


const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>MARK I CONTROL</title>

<style>
body {
  background: #101820;
  color: white;
  font-family: Arial;
  text-align: center;
  user-select: none;
  touch-action: none;
}

h1 { color: #00d9ff; }

button {
  width: 110px;
  height: 70px;
  margin: 8px;
  border: none;
  border-radius: 14px;
  background: #00a8cc;
  color: white;
  font-size: 17px;
  font-weight: bold;
  touch-action: none;
}

button:active {
  background: #007c99;
}

.stop {
  background: #e63946;
}
</style>
</head>

<body>

<h1>MARK I</h1>
<h3>HOLD TO MOVE</h3>

<br>

<button
onpointerdown="startMove(event,'F')"
onpointerup="stopMove(event)"
onpointerleave="stopMove(event)"
onpointercancel="stopMove(event)">
FORWARD
</button>

<br>

<button
onpointerdown="startMove(event,'L')"
onpointerup="stopMove(event)"
onpointerleave="stopMove(event)"
onpointercancel="stopMove(event)">
LEFT
</button>

<button class="stop" onclick="send('S')">
STOP
</button>

<button
onpointerdown="startMove(event,'R')"
onpointerup="stopMove(event)"
onpointerleave="stopMove(event)"
onpointercancel="stopMove(event)">
RIGHT
</button>

<br>

<button
onpointerdown="startMove(event,'B')"
onpointerup="stopMove(event)"
onpointerleave="stopMove(event)"
onpointercancel="stopMove(event)">
BACKWARD
</button>

<script>
let current = null;
let timer = null;

function send(command) {
  fetch('/' + command).catch(()=>{});
}

function startMove(event, command) {
  event.preventDefault();

  if (current === command) return;

  current = command;
  send(command);

  clearInterval(timer);

  // Refresh command while button is held
  timer = setInterval(() => {
    if (current === command) send(command);
  }, 250);
}

function stopMove(event) {
  if (event) event.preventDefault();

  if (current === null) return;

  current = null;
  clearInterval(timer);
  send('S');
}

window.addEventListener('pointerup', stopMove);
window.addEventListener('blur', stopMove);
document.addEventListener('visibilitychange', () => {
  if (document.hidden) stopMove();
});
</script>

</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopRobot();

  WiFi.softAP(ssid, password);

  Serial.print("MARK I IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/html", webpage);
  });

  server.on("/F", []() {
    forward();
    server.send(200, "text/plain", "FORWARD");
  });

  server.on("/B", []() {
    backward();
    server.send(200, "text/plain", "BACKWARD");
  });

  server.on("/L", []() {
    left();
    server.send(200, "text/plain", "LEFT");
  });

  server.on("/R", []() {
    right();
    server.send(200, "text/plain", "RIGHT");
  });

  server.on("/S", []() {
    stopRobot();
    server.send(200, "text/plain", "STOP");
  });

  server.begin();
}

void loop() {
  server.handleClient();
}
