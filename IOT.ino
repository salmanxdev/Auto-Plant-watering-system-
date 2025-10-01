#define BLYNK_TEMPLATE_ID           "TMPL3U5d1IkWG"
#define BLYNK_TEMPLATE_NAME         "Quickstart Device"
#define BLYNK_AUTH_TOKEN            "UvrOYvHrF1Z6_Pzlxpq8VjqATjABFJ0k"
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <BlynkSimpleEsp32.h>
#include <HardwareSerial.h>

// Constants
const char* ssid = "Cafe-402";
const char* password = "########";
const char* blynkAuth = "UvrOYvHrF1Z6_Pzlxpq8VjqATjABFJ0k";
const char* mqttServer = "your_mqtt_server";
const char* sim800Apn = "your_sim800_apn";
const char* sim800Password = "your_sim800_password";
const char* phoneNumber = "+917223828926";

// Pins
const int soilHumidityPin = A0;
const int dhtPin = 2;
const int relayPin = 5;
const int sim800Rx = 9;
const int sim800Tx = 10;

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(dhtPin, DHT22);
HardwareSerial sim800(1);
BlynkTimer timer;

// Send SMS using Sim800l
void sendSMS(String message) {
  sim800.println("AT+CMGF=1"); 
  sim800.println("AT+CMGS=\"+917223828926\""); 
  sim800.println(message); 
  sim800.println((char)26); 
  delay(500);
}

void setup() {
  Serial.begin(115200);
  sim800.begin(9600, SERIAL_8N1, sim800Rx, sim800Tx);
  WiFi.begin(ssid, password);
  client.setServer(mqttServer, 1883);
  dht.begin();
  pinMode(relayPin, OUTPUT);
  Blynk.begin(blynkAuth, ssid, password);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  } else {
    Serial.println("Connected to WiFi");
    Serial.println("IP Address: ");
    Serial.println(WiFi.localIP());
    
    int soilHumidity = analogRead(soilHumidityPin);
    float airHumidity = dht.readHumidity();
    float temperature = dht.readTemperature();
    
    if (client.connected()) {
      client.publish("soilHumidity", String(soilHumidity).c_str());
      client.publish("airHumidity", String(airHumidity).c_str());
      client.publish("temperature", String(temperature).c_str());
    }
    
    if (soilHumidity < 400) {
      digitalWrite(relayPin, HIGH);
      sendSMS("Pump turned ON");
      Blynk.virtualWrite(V0, "Pump ON");
    } else if (soilHumidity > 600) {
      digitalWrite(relayPin, LOW);
      sendSMS("Pump turned OFF");
      Blynk.virtualWrite(V0, "Pump OFF");
    }
    
    Blynk.virtualWrite(V1, soilHumidity);
    Blynk.virtualWrite(V2, airHumidity);
    Blynk.virtualWrite(V3, temperature);
    
    Blynk.run();
    timer.run();
  }
}
