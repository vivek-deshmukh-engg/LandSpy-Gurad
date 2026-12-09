#include <WiFi.h>
#include <WebServer.h>
#include <TinyGPS++.h>
#include <HardwareSerial.h>

// Configure locally before deployment. Never commit real network credentials.
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* AP_SSID = "LandSpy-Setup";
const char* AP_PASSWORD = "CHANGE_THIS_AP_PASSWORD"; // At least 8 characters.

constexpr uint8_t DETECTION_PIN = 13;
constexpr int GPS_RX_PIN = 4;
constexpr int GPS_TX_PIN = 5;
constexpr uint32_t GPS_BAUD = 9600;
constexpr uint32_t GPS_MAX_AGE_MS = 5000;
constexpr size_t MAX_HISTORY_ITEMS = 10;

WebServer server(80);
HardwareSerial gpsModule(1);
TinyGPSPlus gps;

bool sensorInputActive = false;
bool previousSensorInput = false;
bool gpsFixValid = false;
double latitude = 0.0;
double longitude = 0.0;
double gpsSpeedKmph = 0.0;
uint32_t satellites = 0;
double courseDegrees = 0.0;
String detectionHistory[MAX_HISTORY_ITEMS];
size_t historyCount = 0;

void addDetectionEvent() {
  if (!gpsFixValid) {
    Serial.println("Sensor input activated, but no recent GPS fix is available.");
    return;
  }

  String mapUrl = "https://www.google.com/maps/search/?api=1&query=" +
                  String(latitude, 6) + "%2C" + String(longitude, 6);
  String entry = "<p>Sensor input event — " + String(latitude, 6) + ", " +
                 String(longitude, 6) + " — <a href='" + mapUrl +
                 "' target='_blank' rel='noopener'>View map</a></p>";

  if (historyCount < MAX_HISTORY_ITEMS) {
    detectionHistory[historyCount++] = entry;
  } else {
    for (size_t i = 1; i < MAX_HISTORY_ITEMS; i++) {
      detectionHistory[i - 1] = detectionHistory[i];
    }
    detectionHistory[MAX_HISTORY_ITEMS - 1] = entry;
  }
  Serial.println("Sensor input event stored with a recent GPS fix.");
}

void handleRoot() {
  String html = "<!doctype html><html><head><meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='5'><title>LandSpy Guard</title>";
  html += "<style>body{font-family:Arial;background:#203040;color:#f3f6f8;text-align:center;padding:20px}"
          ".card{border:1px solid #e65b5b;padding:15px;border-radius:10px;margin:12px auto;max-width:650px}"
          "a{color:#7ed7ff}</style></head><body><h1>LandSpy Guard</h1>";

  html += "<div class='card'><p><b>Sensor input:</b> ";
  html += sensorInputActive ? "ACTIVE" : "INACTIVE";
  html += "</p><p><b>GPS fix:</b> ";
  html += gpsFixValid ? "VALID (recent)" : "UNAVAILABLE / STALE";
  html += "</p><p><b>Speed:</b> " + String(gpsSpeedKmph, 2) + " km/h</p>";
  html += "<p><b>Satellites:</b> " + String(satellites) + "</p>";
  html += "<p><b>Course:</b> " + String(courseDegrees, 2) + " degrees</p>";

  if (gpsFixValid) {
    html += "<p><b>Latitude:</b> " + String(latitude, 6) + "</p>";
    html += "<p><b>Longitude:</b> " + String(longitude, 6) + "</p>";
    html += "<p><a href='https://www.google.com/maps/search/?api=1&query=" +
            String(latitude, 6) + "%2C" + String(longitude, 6) +
            "' target='_blank' rel='noopener'>Open current position in Maps</a></p>";
  }
  html += "</div><div class='card'><h2>Recent sensor-input events</h2>";
  if (historyCount == 0) html += "<p>No events recorded in this session.</p>";
  for (size_t i = 0; i < historyCount; i++) html += detectionHistory[i];
  html += "</div><p>Academic prototype only. Sensor activation is not proof of any hazardous object.</p>";
  html += "</body></html>";
  server.send(200, "text/html; charset=utf-8", html);
}

void connectNetwork() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to configured Wi-Fi");
  const uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(300);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi connected.");
    Serial.print("Dashboard IP: ");
    Serial.println(WiFi.localIP());
    return;
  }

  Serial.println("\nWi-Fi connection timed out; starting fallback access point.");
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(AP_SSID, AP_PASSWORD)) {
    Serial.println("Access point startup failed. Check AP credentials and power.");
    return;
  }
  Serial.print("Connect to AP: ");
  Serial.println(AP_SSID);
  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());
}

void setup() {
  Serial.begin(115200);
  pinMode(DETECTION_PIN, INPUT);
  gpsModule.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);

  connectNetwork();
  server.on("/", handleRoot);
  server.begin();
  Serial.println("HTTP server started.");
}

void loop() {
  server.handleClient();

  while (gpsModule.available() > 0) {
    gps.encode(gpsModule.read());
  }

  gpsFixValid = gps.location.isValid() && gps.location.age() < GPS_MAX_AGE_MS;
  if (gpsFixValid) {
    latitude = gps.location.lat();
    longitude = gps.location.lng();
  }
  gpsSpeedKmph = gps.speed.isValid() ? gps.speed.kmph() : 0.0;
  satellites = gps.satellites.isValid() ? gps.satellites.value() : 0;
  courseDegrees = gps.course.isValid() ? gps.course.deg() : 0.0;

  sensorInputActive = digitalRead(DETECTION_PIN) == HIGH;
  if (sensorInputActive && !previousSensorInput) {
    addDetectionEvent();
  }
  previousSensorInput = sensorInputActive;
  delay(10);
}
