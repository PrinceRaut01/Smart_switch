#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>

// Wi-Fi Access Point Info 
const char* ssid = "ESP_Switch";
const char* password = "12345678";

// Relay Configuration
#define RELAY_PIN D5   // Active LOW
ESP8266WebServer server(80);
DNSServer dnsServer;

// Function to Generate HTML
String getHTML(bool state) {
  String toggleState = state ? "checked" : "";
  String statusText = state ? "ON" : "OFF";
  String color = state ? "#28a745" : "#dc3545";

  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>Smart Relay Control</title>";
  html += "<style>";
  html += "body{font-family:Arial;text-align:center;background:#f4f4f9;margin:0;padding:0;";
  html += "display:flex;flex-direction:column;justify-content:center;align-items:center;height:100vh;}";
  html += "h1{color:#333;margin-bottom:40px;font-size:50px;}";
  
  //Vertical switch styling 
  html += ".switch{position:relative;display:inline-block;width:200px;height:400px;}";
  html += ".switch input{display:none;}";
  html += ".slider{position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;";
  html += "background-color:#ccc;transition:0.4s;border-radius:200px;}";
  html += ".slider:before{position:absolute;content:'';height:180px;width:180px;left:10px;bottom:10px;";
  html += "background-color:white;transition:0.4s;border-radius:50%;}";
  html += "input:checked + .slider{background-color:#28a745;}";
  html += "input:checked + .slider:before{transform:translateY(-200px);}"; // vertical move

  //Labels (ON / OFF text)
  html += ".slider:after{content:'OFF';position:absolute;color:white;font-size:40px;font-weight:bold;";
  html += "left:50%;top:75%;transform:translate(-50%,-50%);transition:0.4s;}";
  html += "input:checked + .slider:after{content:'ON';top:25%;}";

  html += ".status{margin-top:60px;font-size:70px;color:" + color + ";font-weight:bold;}";
  html += "</style></head><body>";
  
  html += "<h1>Hi MAMA</h1>";
  html += "<label class='switch'>";
  html += "<input type='checkbox' onchange=\"toggleRelay(this)\" " + toggleState + ">";
  html += "<span class='slider'></span></label>";
  html += "<div class='status'>Relay is " + statusText + "</div>";
  
  html += "<script>";
  html += "function toggleRelay(e){";
  html += "fetch(e.checked ? '/on' : '/off');";
  html += "setTimeout(()=>location.reload(),400);";
  html += "}";
  html += "</script></body></html>";
  return html;
}

//Web Routes
void handleRoot() {
  bool relayState = (digitalRead(RELAY_PIN) == LOW);
  server.send(200, "text/html", getHTML(relayState));
}

void handleOn() {
  digitalWrite(RELAY_PIN, LOW); // Active LOW = ON
  server.send(200, "text/html", getHTML(true));
}

void handleOff() {
  digitalWrite(RELAY_PIN, HIGH); // OFF
  server.send(200, "text/html", getHTML(false));
}

//Setup
void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Relay OFF initially

  // Start Access Point
  WiFi.softAP(ssid, password);
  delay(100);
  Serial.println();
  Serial.println("Access Point Started!");
  Serial.print("Connect to WiFi: "); Serial.println(ssid);
  Serial.print("IP Address: "); Serial.println(WiFi.softAPIP());

  // Captive Portal Setup
  dnsServer.start(53, "*", WiFi.softAPIP()); // Redirect all domains to ESP
  Serial.println("Captive portal DNS server started");

  // Web Routes
  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.onNotFound([]() { server.sendHeader("Location", "/", true); server.send(302, "text/plain", ""); });

  server.begin();
  Serial.println("HTTP server started");
}

//Loop
void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}
