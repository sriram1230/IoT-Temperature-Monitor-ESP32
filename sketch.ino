
#define BLYNK_TEMPLATE_ID   "TMPL3KtpXc_y5"
#define BLYNK_TEMPLATE_NAME "Temp Monitor"
#define BLYNK_AUTH_TOKEN    "MWKFwqqIF5JX-_ussebDCqdCYdRswoQq"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "DHTesp.h"

// Wokwi's virtual WiFi network
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

const int DHT_PIN = 15;
DHTesp dhtSensor;

BlynkTimer timer;

void sendSensorData() {
  TempAndHumidity  data = dhtSensor.getTempAndHumidity();
  
  if (isnan(data.temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  
  // Send temperature to Blynk Virtual Pin V0
  Blynk.virtualWrite(V0, data.temperature);
  
  Serial.print("Temperature: ");
  Serial.print(data.temperature);
  Serial.println(" °C");
}

void setup() {
  Serial.begin(115200);
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Send data to Blynk every 2 seconds
  timer.setInterval(2000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run(); 
}
