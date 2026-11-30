#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <WiFi.h>
#include <WiFiManager.h>
#include <WebServer.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include <time.h>

static const char ROOT_CA[] = R"PEM(
-----BEGIN CERTIFICATE-----
MIIFVzCCAz+gAwIBAgINAgPlk28xsBNJiGuiFzANBgkqhkiG9w0BAQwFADBHMQsw
CQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2VzIExMQzEU
MBIGA1UEAxMLR1RTIFJvb3QgUjEwHhcNMTYwNjIyMDAwMDAwWhcNMzYwNjIyMDAw
MDAwWjBHMQswCQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZp
Y2VzIExMQzEUMBIGA1UEAxMLR1RTIFJvb3QgUjEwggIiMA0GCSqGSIb3DQEBAQUA
A4ICDwAwggIKAoICAQC2EQKLHuOhd5s73L+UPreVp0A8of2C+X0yBoJx9vaMf/vo
27xqLpeXo4xL+Sv2sfnOhB2x+cWX3u+58qPpvBKJXqeqUqv4IyfLpLGcY9vXmX7w
Cl7raKb0xlpHDU0QM+NOsROjyBhsS+z8CZDfnWQpJSMHobTSPS5g4M/SCYe7zUjw
TcLCeoiKu7rPWRnWr4+wB7CeMfGCwcDfLqZtbBkOtdh+JhpFAz2weaSUKK0Pfybl
qAj+lug8aJRT7oM6iCsVlgmy4HqMLnXWnOunVmSPlk9orj2XwoSPwLxAwAtcvfaH
szVsrBhQf4TgTM2S0yDpM7xSma8ytSmzJSq0SPly4cpk9+aCEI3oncKKiPo4Zor8
Y/kB+Xj9e1x3+naH+uzfsQ55lVe0vSbv1gHR6xYKu44LtcXFilWr06zqkUspzBmk
MiVOKvFlRNACzqrOSbTqn3yDsEB750Orp2yjj32JgfpMpf/VjsPOS+C12LOORc92
wO1AK/1TD7Cn1TsNsYqiA94xrcx36m97PtbfkSIS5r762DL8EGMUUXLeXdYWk70p
aDPvOmbsB4om3xPXV2V4J95eSRQAogB/mqghtqmxlbCluQ0WEdrHbEg8QOB+DVrN
VjzRlwW5y0vtOUucxD/SVRNuJLDWcfr0wbrM7Rv1/oFB2ACYPTrIrnqYNxgFlQID
AQABo0IwQDAOBgNVHQ8BAf8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAdBgNVHQ4E
FgQU5K8rJnEaK0gnhS9SZizv8IkTcT4wDQYJKoZIhvcNAQEMBQADggIBAJ+qQibb
C5u+/x6Wki4+omVKapi6Ist9wTrYggoGxval3sBOh2Z5ofmmWJyq+bXmYOfg6LEe
QkEzCzc9zolwFcq1JKjPa7XSQCGYzyI0zzvFIoTgxQ6KfF2I5DUkzps+GlQebtuy
h6f88/qBVRRiClmpIgUxPoLW7ttXNLwzldMXG+gnoot7TiYaelpkttGsN/H9oPM4
7HLwEXWdyzRSjeZ2axfG34arJ45JK3VmgRAhpuo+9K4l/3wV3s6MJT/KYnAK9y8J
ZgfIPxz88NtFMN9iiMG1D53Dn0reWVlHxYciNuaCp+0KueIHoI17eko8cdLiA6Ef
MgfdG+RCzgwARWGAtQsgWSl4vflVy2PFPEz0tv/bal8xa5meLMFrUKTX5hgUvYU/
Z6tGn6D/Qqc6f1zLXbBwHSs09dR2CQzreExZBfMzQsNhFRAbd03OIozUhfJFfbdT
6u9AWpQKXCBfTkBdYiJ23//OYb2MI3jSNwLgjt7RETeJ9r/tSQdirpLsQBqvFAnZ
0E6yove+7u7Y/9waLd64NnHi/Hm3lCXRSHNboTXns5lndcEZOitHTtNCjv0xyBZm
2tIMPNuzjsmhDYAPexZ3FL//2wmUspO8IFgV6dtxQ/PeEMMA3KgqlbbC1j+Qa3bb
bP6MvPJwNQzcmRk13NfIRmPVNnGuV/u3gm3c
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIFVzCCAz+gAwIBAgINAgPlrsWNBCUaqxElqjANBgkqhkiG9w0BAQwFADBHMQsw
CQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2VzIExMQzEU
MBIGA1UEAxMLR1RTIFJvb3QgUjIwHhcNMTYwNjIyMDAwMDAwWhcNMzYwNjIyMDAw
MDAwWjBHMQswCQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZp
Y2VzIExMQzEUMBIGA1UEAxMLR1RTIFJvb3QgUjIwggIiMA0GCSqGSIb3DQEBAQUA
A4ICDwAwggIKAoICAQDO3v2m++zsFDQ8BwZabFn3GTXd98GdVarTzTukk3LvCvpt
nfbwhYBboUhSnznFt+4orO/LdmgUud+tAWyZH8QiHZ/+cnfgLFuv5AS/T3KgGjSY
6Dlo7JUle3ah5mm5hRm9iYz+re026nO8/4Piy33B0s5Ks40FnotJk9/BW9BuXvAu
MC6C/Pq8tBcKSOWIm8Wba96wyrQD8Nr0kLhlZPdcTK3ofmZemde4wj7I0BOdre7k
RXuJVfeKH2JShBKzwkCX44ofR5GmdFrS+LFjKBC4swm4VndAoiaYecb+3yXuPuWg
f9RhD1FLPD+M2uFwdNjCaKH5wQzpoeJ/u1U8dgbuak7MkogwTZq9TwtImoS1mKPV
+3PBV2HdKFZ1E66HjucMUQkQdYhMvI35ezzUIkgfKtzra7tEscszcTJGr61K8Yzo
dDqs5xoic4DSMPclQsciOzsSrZYuxsN2B6ogtzVJV+mSSeh2FnIxZyuWfoqjx5RW
Ir9qS34BIbIjMt/kmkRtWVtd9QCgHJvGeJeNkP+byKq0rxFROV7Z+2et1VsRnTKa
G73VululycslaVNVJ1zgyjbLiGH7HrfQy+4W+9OmTN6SpdTi3/UGVN4unUu0kzCq
gc7dGtxRcw1PcOnlthYhGXmy5okLdWTK1au8CcEYof/UVKGFPP0UJAOyh9OktwID
AQABo0IwQDAOBgNVHQ8BAf8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAdBgNVHQ4E
FgQUu//KjiOfT5nK2+JopqUVJxce2Q4wDQYJKoZIhvcNAQEMBQADggIBAB/Kzt3H
vqGf2SdMC9wXmBFqiN495nFWcrKeGk6c1SuYJF2ba3uwM4IJvd8lRuqYnrYb/oM8
0mJhwQTtzuDFycgTE1XnqGOtjHsB/ncw4c5omwX4Eu55MaBBRTUoCnGkJE+M3DyC
B19m3H0Q/gxhswWV7uGugQ+o+MePTagjAiZrHYNSVc61LwDKgEDg4XSsYPWHgJ2u
NmSRXbBoGOqKYcl3qJfEycel/FVL8/B/uWU9J2jQzGv6U53hkRrJXRqWbTKH7QMg
yALOWr7Z6v2yTcQvG99fevX4i8buMTolUVVnjWQye+mew4K6Ki3pHrTgSAai/Gev
HyICc/sgCq+dVEuhzf9gR7A/Xe8bVr2XIZYtCtFenTgCR2y59PYjJbigapordwj6
xLEokCZYCDzifqrXPW+6MYgKBesntaFJ7qBFVHvmJ2WZICGoo7z7GJa7Um8M7YNR
TOlZ4iBgxcJlkoKM8xAfDoqXvneCbT+PHV28SSe9zE8P4c52hgQjxcCMElv924Sg
JPFI/2R80L5cFtHvma3AH/vLrrw4IgYmZNralw4/KBVEqE8AyvCazM90arQ+POuV
7LXTWtiBmelDGDfrs7vRWGJB82bSj6p4lVQgw1oudCvV0b4YacCs1aTPObpRhANl
6WLAYv7YTVWW4tAR+kg0Eeye7QUd5MjWHYbL
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIICCTCCAY6gAwIBAgINAgPluILrIPglJ209ZjAKBggqhkjOPQQDAzBHMQswCQYD
VQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2VzIExMQzEUMBIG
A1UEAxMLR1RTIFJvb3QgUjMwHhcNMTYwNjIyMDAwMDAwWhcNMzYwNjIyMDAwMDAw
WjBHMQswCQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2Vz
IExMQzEUMBIGA1UEAxMLR1RTIFJvb3QgUjMwdjAQBgcqhkjOPQIBBgUrgQQAIgNi
AAQfTzOHMymKoYTey8chWEGJ6ladK0uFxh1MJ7x/JlFyb+Kf1qPKzEUURout736G
jOyxfi//qXGdGIRFBEFVbivqJn+7kAHjSxm65FSWRQmx1WyRRK2EE46ajA2ADDL2
4CejQjBAMA4GA1UdDwEB/wQEAwIBhjAPBgNVHRMBAf8EBTADAQH/MB0GA1UdDgQW
BBTB8Sa6oC2uhYHP0/EqEr24Cmf9vDAKBggqhkjOPQQDAwNpADBmAjEA9uEglRR7
VKOQFhG/hMjqb2sXnh5GmCCbn9MN2azTL818+FsuVbu/3ZL3pAzcMeGiAjEA/Jdm
ZuVDFhOD3cffL74UOO0BzrEXGhF16b0DjyZ+hOXJYKaV11RZt+cRLInUue4X
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIICCTCCAY6gAwIBAgINAgPlwGjvYxqccpBQUjAKBggqhkjOPQQDAzBHMQswCQYD
VQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2VzIExMQzEUMBIG
A1UEAxMLR1RTIFJvb3QgUjQwHhcNMTYwNjIyMDAwMDAwWhcNMzYwNjIyMDAwMDAw
WjBHMQswCQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2Vz
IExMQzEUMBIGA1UEAxMLR1RTIFJvb3QgUjQwdjAQBgcqhkjOPQIBBgUrgQQAIgNi
AATzdHOnaItgrkO4NcWBMHtLSZ37wWHO5t5GvWvVYRg1rkDdc/eJkTBa6zzuhXyi
QHY7qca4R9gq55KRanPpsXI5nymfopjTX15YhmUPoYRlBtHci8nHc8iMai/lxKvR
HYqjQjBAMA4GA1UdDwEB/wQEAwIBhjAPBgNVHRMBAf8EBTADAQH/MB0GA1UdDgQW
BBSATNbrdP9JNqPV2Py1PsVq8JQdjDAKBggqhkjOPQQDAwNpADBmAjEA6ED/g94D
9J+uHXqnLrmvT/aDHQ4thQEd0dlq7A/Cr8deVl5c1RxYIigL9zC2L7F8AjEA8GE8
p/SgguMh1YQdc4acLa/KNJvxn7kjNuK8YAOdgLOaVsjh4rsUecrNIdSUtUlD
-----END CERTIFICATE-----
)PEM";

// ================================
// SENSOR PINS
// ================================

#define FLOW_SENSOR_PIN 27
#define TRIG_PIN 25
#define ECHO_PIN 26

// ================================
// WIFI MANAGER CONFIGURATION
// ================================

WiFiManager wifiManager;

const char* setupAPName = "AgriMonitor-Setup";
const char* setupAPPassword = "YOUR_AP_PASSWORD";

// ================================
// FIREBASE CONFIGURATION
// ================================

#define API_KEY "YOUR_FIREBASE_API_KEY"

#define DATABASE_URL "https://agrimonitor-iot-default-rtdb.asia-southeast1.firebasedatabase.app"

#define USER_EMAIL "YOUR_EMAIL"
#define USER_PASSWORD "YOUR_PASSWORD"

// Firebase Authentication
UserAuth user_auth(
  API_KEY,
  USER_EMAIL,
  USER_PASSWORD,
  3000
);

FirebaseApp app;

WiFiClientSecure ssl_client;

using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client);

RealtimeDatabase Database;

// ================================
// SENSOR CALIBRATION
// ================================

const float EMPTY_DISTANCE = 22.16;
const float FULL_DISTANCE = 5.90;

const float calibrationFactor = 7.7167;
const float pulsesPerLiter = 463.0;

// ================================
// SENSOR VARIABLES
// ================================

volatile unsigned long pulseCount = 0;

unsigned long previousMillis = 0;
unsigned long previousFirebaseMillis = 0;

const unsigned long firebaseInterval = 5000;

float flowRate = 0.0;
float totalLiters = 0.0;
float waterLevel = -1.0;
float distance = -1.0;

bool firebaseReady = false;
bool hasReading = false;
bool uploadPending = false;

portMUX_TYPE pulseMux =
  portMUX_INITIALIZER_UNLOCKED;

// Local Web Server
WebServer server(80);

// ================================
// WIFI MANAGER CALLBACK
// ================================

void configModeCallback(WiFiManager *manager) {

  Serial.println();
  Serial.println("WiFi Configuration Mode");
  Serial.println("Connect your phone to:");

  Serial.print("Hotspot: ");
  Serial.println(setupAPName);

  Serial.print("Configuration IP: ");
  Serial.println(WiFi.softAPIP());
}

// ================================
// CONNECT TO WIFI
// ================================

void connectToWiFi() {

  WiFi.mode(WIFI_STA);

  WiFi.setAutoReconnect(true);

  wifiManager.setAPCallback(configModeCallback);

  wifiManager.setConnectTimeout(20);

  wifiManager.setConfigPortalTimeout(180);

  Serial.println("Connecting to saved WiFi...");

  bool connected = wifiManager.autoConnect(
    setupAPName,
    setupAPPassword
);

  if (!connected) {

    Serial.println("WiFi connection failed.");
    Serial.println("Restarting ESP32...");

    delay(3000);

    ESP.restart();
  }

  Serial.println();
  Serial.println("WiFi Connected Successfully!");

  Serial.print("Connected Network: ");
  Serial.println(WiFi.SSID());

  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());
}

// ================================
// FLOW SENSOR INTERRUPT
// ================================

void IRAM_ATTR countPulse() {

  portENTER_CRITICAL_ISR(&pulseMux);

  pulseCount++;

  portEXIT_CRITICAL_ISR(&pulseMux);
}

// ================================
// CREATE SENSOR JSON
// ================================

String createSensorJSON(bool cloudData) {

  String json = "{";

  json += "\"flowRate\":" + String(flowRate, 2);

  json += ",\"totalWater\":" +
          String(totalLiters, 3);

  json += ",\"distance\":";

  if (distance < 0) {
    json += "null";
  } else {
    json += String(distance, 2);
  }

  json += ",\"waterLevel\":";

  if (waterLevel < 0) {
    json += "null";
  } else {
    json += String(waterLevel, 2);
  }

  json += ",\"status\":\"";
  json += (flowRate > 0 ? "FLOWING" : "NO FLOW");
  json += "\"";

  if (cloudData) {
    json += ",\"lastUpdated\":{\".sv\":\"timestamp\"}";
  }

  json += "}";

  return json;
}

// ================================
// LOCAL WEB SERVER
// ================================

void handleRoot() {

  server.send(
    200,
    "text/plain",
    "AgriMonitor ESP32 is Online!"
  );
}

void handleData() {

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  server.sendHeader(
    "Cache-Control",
    "no-store"
  );

  server.send(
    200,
    "application/json",
    createSensorJSON(false)
  );
}

// ================================
// ULTRASONIC SENSOR
// ================================

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1.0;
  }

  float measuredDistance =
    duration * 0.0343 / 2.0;

  if (measuredDistance < 2.0 ||
      measuredDistance > 400.0) {

    return -1.0;
  }

  return measuredDistance;
}

// ================================
// WATER LEVEL PERCENTAGE
// ================================

float calculateWaterLevel(
  float measuredDistance
) {

  if (measuredDistance < 0) {
    return -1.0;
  }

  float percentage =
    ((EMPTY_DISTANCE - measuredDistance) /
    (EMPTY_DISTANCE - FULL_DISTANCE)) * 100.0;

  return constrain(
    percentage,
    0.0,
    100.0
  );
}

// ================================
// FIREBASE CALLBACK
// ================================

void processData(AsyncResult &result) {

  if (result.isEvent()) {

    Serial.print("Firebase Event: ");
    Serial.println(
      result.appEvent().message()
    );
  }

  if (result.isError()) {

    Serial.print("Firebase Error: ");
    Serial.println(
      result.error().message()
    );

    Serial.print("Error Code: ");
    Serial.println(
      result.error().code()
    );

    if (result.uid() == "sensorUpload") {
      uploadPending = false;
    }

    return;
  }

  if (result.available() &&
      result.uid() == "sensorUpload") {

    uploadPending = false;

    Serial.println(
      "Sensor data uploaded to Firebase!"
    );
  }
}

// ================================
// SEND SENSOR DATA TO FIREBASE
// ================================

void sendToFirebase() {

  String json = createSensorJSON(true);

  uploadPending = true;

  Database.set<object_t>(
    aClient,
    "/sensorData",
    object_t(json),
    processData,
    "sensorUpload"
  );
}

// ================================
// SETUP
// ================================

void setup() {

  Serial.begin(115200);

  pinMode(FLOW_SENSOR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Connect using WiFiManager
  connectToWiFi();

  // Synchronize clock before validating server certificates
  configTime(0, 0, "time.google.com", "pool.ntp.org");
  Serial.println("Synchronizing time...");
  unsigned long syncStart = millis();
  while (time(nullptr) < 1767225600 && millis() - syncStart < 60000UL) {
    delay(500);
  }
  if (time(nullptr) < 1767225600) {
    Serial.println("Time synchronization failed. Restarting...");
    delay(3000);
    ESP.restart();
  }
  Serial.println("Time synchronized!");
  ssl_client.setCACert(ROOT_CA);
  Serial.println("TLS certificate verification enabled.");

  Serial.println("Connecting to Firebase...");

  initializeApp(
    aClient,
    app,
    getAuth(user_auth),
    processData,
    "authTask"
  );

  app.getApp<RealtimeDatabase>(Database);

  Database.url(DATABASE_URL);

  // Start local web server
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  previousMillis = millis();

  attachInterrupt(
    digitalPinToInterrupt(FLOW_SENSOR_PIN),
    countPulse,
    RISING
  );

  Serial.println("Web Server Started!");
  Serial.println("AgriMonitor System Ready!");
}

// ================================
// MAIN LOOP
// ================================

void loop() {

  server.handleClient();

  // Maintain Firebase authentication
  app.loop();

  if (app.ready() && !firebaseReady) {

    firebaseReady = true;

    Serial.println(
      "Firebase Connected Successfully!"
    );
  }

  if (!app.ready()) {
    firebaseReady = false;
  }

  unsigned long currentMillis = millis();

  // Read sensors every second
  if (currentMillis - previousMillis >= 1000) {

    unsigned long currentPulses;

    portENTER_CRITICAL(&pulseMux);

    currentMillis = millis();
    currentPulses = pulseCount;
    pulseCount = 0;

    portEXIT_CRITICAL(&pulseMux);

    float elapsedTime =
      (currentMillis - previousMillis) / 1000.0;

    previousMillis = currentMillis;

    // Calculate flow rate
    float frequency =
      currentPulses / elapsedTime;

    flowRate =
      frequency / calibrationFactor;

    // Calculate total volume
    totalLiters +=
      currentPulses / pulsesPerLiter;

    // Read ultrasonic sensor
    distance = getDistance();

    waterLevel =
      calculateWaterLevel(distance);

    hasReading = true;

    // Display sensor readings
    Serial.print("Distance: ");

    if (distance < 0) {

      Serial.println("Invalid Reading");

    } else {

      Serial.print(distance, 2);
      Serial.println(" cm");
    }

    Serial.print("Water Level: ");

    if (waterLevel < 0) {

      Serial.println("Invalid Reading");

    } else {

      Serial.print(waterLevel, 2);
      Serial.println(" %");
    }

    Serial.print("Pulse Count: ");
    Serial.print(currentPulses);

    Serial.print(" | Flow Rate: ");
    Serial.print(flowRate, 2);
    Serial.print(" L/min");

    Serial.print(" | Total Water: ");
    Serial.print(totalLiters, 3);
    Serial.print(" L");

    Serial.print(" | Status: ");

    Serial.println(
      flowRate > 0 ? "FLOWING" : "NO FLOW"
    );

    Serial.println(
      "--------------------------------"
    );
  }

  // Upload readings every 5 seconds
  currentMillis = millis();

  if (WiFi.status() == WL_CONNECTED &&
      app.ready() &&
      hasReading &&
      !uploadPending &&
      currentMillis - previousFirebaseMillis
      >= firebaseInterval) {

    previousFirebaseMillis = currentMillis;

    sendToFirebase();
  }
}
