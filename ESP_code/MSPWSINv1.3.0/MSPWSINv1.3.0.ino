
#include "AdafruitIO_WiFi.h"
//#include <DHT.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include "Adafruit_BME680.h"

#define WLAN_SSID       "..."
#define WLAN_PASSWORT   "..."
#define AIO_USERNAME    "..."  
#define AIO_KEY         "..."  

AdafruitIO_Feed *feed_temp  = io.feed("temperaturIN");
AdafruitIO_Feed *feed_humi  = io.feed("luftfeuchtigkeitIN");
AdafruitIO_Feed *feed_gas  = io.feed("gasIN");
AdafruitIO_Feed *feed_pressure  = io.feed("pressureIN");
  
AdafruitIO_WiFi io(AIO_USERNAME, AIO_KEY, WLAN_SSID, WLAN_PASSWORT);
    

#define BME_SCK 13
#define BME_MISO 12
#define BME_MOSI 11
#define BME_CS 10

#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_BME680 bme(&Wire); // I2C 

void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println(F("BME680 beginn"));

  Serial.print("Verbinde mit Adafruit IO");
  io.connect();


  while (io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\n✓ Verbunden mit Adafruit IO!");
  Serial.println("Dashboard: https://io.adafruit.com/" + String(AIO_USERNAME) + "/dashboards");

  if (!bme.begin()) {
    Serial.println("Could not find a valid BME680 sensor, check wiring!");
    while (1);
  }

  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150); // 320*C for 150 ms
}

void loop() {
  io.run();
  if (! bme.performReading()) {
    Serial.println("Failed to perform reading :(");
    return;
  }
    Serial.print("Temperature = ");
    Serial.print(bme.temperature);
    Serial.println(" *C");
    feed_temp->save(bme.temperature);

  Serial.print("Pressure = ");
  Serial.print(bme.pressure / 100.0);
  Serial.println(" hPa");

  Serial.print("Humidity = ");
  Serial.print(bme.humidity);
  Serial.println(" %");
  feed_humi->save(bme.humidity);

  Serial.print("Gas = ");
  Serial.print(bme.gas_resistance / 1000.0);
  Serial.println(" KOhms");
  feed_gas->save(bme.gas_resistance / 1000.0);

  Serial.print("Approx. Altitude = ");
  Serial.print(bme.readAltitude(SEALEVELPRESSURE_HPA));
  Serial.println(" m");
  feed_pressure->save(bme.readAltitude(SEALEVELPRESSURE_HPA));

  Serial.println();
  delay(300000);
}
