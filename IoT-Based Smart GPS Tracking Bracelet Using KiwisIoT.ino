
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// GPS Configuration
#define GPS_RX D5
#define GPS_TX D6

SoftwareSerial gpsSerial(GPS_RX, GPS_TX);

// GPS Object
TinyGPSPlus gps;

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);

// Data sending interval
unsigned long previousMillis = 0;
const unsigned long interval = 5000;

// GPS fix validity
const unsigned long GPS_MAX_AGE = 5000;

void setup() {

  Serial.begin(115200);
  gpsSerial.begin(9600);

  Serial.println();
  Serial.println("SMART GPS TRACKING BRACELET");

  kiwisiot.begin();

  Serial.println("Waiting for GPS satellite fix...");
}

void loop() {

  kiwisiot.run();

  // Read incoming GPS data
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Check GPS validity
    bool gpsValid =
      gps.location.isValid() &&
      gps.location.age() < GPS_MAX_AGE;

    if (gpsValid) {

      double latitude = gps.location.lat();
      double longitude = gps.location.lng();

      // Combine latitude and longitude
      String gpsData =
        String(latitude, 6) + "," +
        String(longitude, 6);

      // Serial Monitor
      Serial.println("--------------------------");

      Serial.print("Latitude: ");
      Serial.println(latitude, 6);

      Serial.print("Longitude: ");
      Serial.println(longitude, 6);

      Serial.print("GPS Data: ");
      Serial.println(gpsData);

      // Send complete GPS location
      kiwisiot.send("0", gpsData);

      Serial.println("GPS Location sent to KiwisIoT");
      Serial.println("--------------------------");

    } else {

      Serial.println("Waiting for valid GPS location...");
    }
  }
}
