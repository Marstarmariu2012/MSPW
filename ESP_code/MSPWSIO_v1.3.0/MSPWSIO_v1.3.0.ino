

#include "AdafruitIO_WiFi.h"
#include <DHT.h>

#define WLAN_SSID       "..."
#define WLAN_PASSWORT   "..."
#define AIO_USERNAME    "..."  
#define AIO_KEY         "..."             

#define DHTPIN  4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

AdafruitIO_WiFi io(AIO_USERNAME, AIO_KEY, WLAN_SSID, WLAN_PASSWORT);

AdafruitIO_Feed *feed_temp  = io.feed("temperatur");
AdafruitIO_Feed *feed_humi  = io.feed("luftfeuchtigkeit");

const unsigned long INTERVALL_MS = 60000; 
unsigned long letztesSenden = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== Garten Wetterstation (Adafruit IO) ===");

  dht.begin();
  delay(2000);

  Serial.print("Verbinde mit Adafruit IO");
  io.connect();


  while (io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\n✓ Verbunden mit Adafruit IO!");
  Serial.println("Dashboard: https://io.adafruit.com/" + String(AIO_USERNAME) + "/dashboards");
}


void loop() {
  io.run();

  if (millis() - letztesSenden >= INTERVALL_MS) {
    letztesSenden = millis();

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      Serial.println("FEHLER: Sensor nicht lesbar!");
      return;
    }

    feed_temp->save(t);
    feed_humi->save(h);

    Serial.printf("✓ Gesendet: %.1f °C  |  %.0f %%\n", t, h);
  }
}
