#include <WiFi.h>
#include <Firebase_ESP_Client.h>

/* ================= CONFIGURATION ================= */
#define RELAY_COUNT 4
#define WIFI_LED    2

/* ================= WIFI ================= */
const char* ssid     = "";
const char* password = "";

/* ================= FIREBASE ================= */
#define API_KEY       ""
#define DATABASE_URL  ""
#define USER_EMAIL    ""
#define USER_PASSWORD ""

/* ================= PIN CONFIG ================= */
const uint8_t RELAY_PINS[RELAY_COUNT] = {23, 19, 18, 5};

/* ================= FIREBASE OBJECT ================= */
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

/* ================= WIFI LED BLINK ================= */
unsigned long previousMillis = 0;
const unsigned long BLINK_INTERVAL = 500;
bool ledState = LOW;

/* ================= WIFI LED HANDLER ================= */
void handleWifiLed() {
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(WIFI_LED, HIGH);
    return;
  }

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= BLINK_INTERVAL) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(WIFI_LED, ledState);
  }
}

/* ================= SETUP ================= */
void setup() {
  Serial.begin(115200);

  // WiFi LED
  pinMode(WIFI_LED, OUTPUT);
  digitalWrite(WIFI_LED, LOW);

  // Relay initialization (Active LOW)
  for (uint8_t i = 0; i < RELAY_COUNT; i++) {
    pinMode(RELAY_PINS[i], OUTPUT);
    digitalWrite(RELAY_PINS[i], HIGH); // Relay OFF
  }

  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    handleWifiLed();
    delay(100);
  }

  Serial.println("WiFi Connected");
  digitalWrite(WIFI_LED, HIGH);

  // Firebase configuration
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

/* ================= LOOP ================= */
void loop() {
  handleWifiLed();

  if (Firebase.ready()) {
    for (uint8_t i = 0; i < RELAY_COUNT; i++) {
      String path = "/relay" + String(i + 1);

      if (Firebase.RTDB.getBool(&fbdo, path.c_str())) {
        bool state = fbdo.boolData();
        digitalWrite(RELAY_PINS[i], state ? LOW : HIGH);
      }
    }
  }

  delay(50);
}
