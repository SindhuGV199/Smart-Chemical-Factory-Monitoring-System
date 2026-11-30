#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

//================= WiFi =================
const char* ssid = "realme";
const char* password = "12345678";

//================= MQTT =================
const char* mqtt_server = "broker.hivemq.com";
const int mqttPort = 1883;
const char* mqtt_User = "Add";
const char* mqtt_Password = "Add";

// Publish Topics
const char* pubTempTopic     = "team3/factory/temperature";
const char* pubHumidTopic    = "team3/factory/humidity";
const char* pubDistanceTopic = "team3/factory/distance";
const char* pubGasTopic      = "team3/factory/gas";

// Subscribe Topics
const char* ledTopic = "team3/factory/LED";
const char* lcdTopic = "team3/factory/lcd";

//================= GPIO =================

// LEDs
const int redLED    = 27;
const int greenLED  = 25;
const int yellowLED = 26;
const int whiteLED  = 5;

// DHT11
#define DHTPIN 15
#define DHTTYPE DHT11

// Ultrasonic
#define TRIG_PIN 23
#define ECHO_PIN 19

// Gas Sensor
#define GAS_PIN 34

//================= Objects =================
WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

//================= Variables =================
unsigned long lastSensorRead = 0;
const long sensorInterval = 5000;

//================= WiFi =================
void setup_wifi()
{
  Serial.println("Connecting WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

//================= MQTT =================

void reconnect()
{
  while (!client.connected())
  {
    Serial.println("Connecting MQTT...");

    String clientId = "ESP32-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (client.connect(clientId.c_str()))
    {
      Serial.println("MQTT Connected!");

      client.subscribe(ledTopic);
      client.subscribe(lcdTopic);

      Serial.println("Subscribed to LED and LCD topics");
    }
    else
    {
      Serial.print("MQTT failed, rc = ");
      Serial.println(client.state());

      Serial.print("WiFi status: ");
      Serial.println(WiFi.status());

      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());

      delay(5000);
    }
  }
}


//================= LED Control =================
void controlLED(String msg)
{
  if (msg == "on1")
    digitalWrite(redLED, HIGH);

  else if (msg == "off1")
    digitalWrite(redLED, LOW);

  else if (msg == "on2")
    digitalWrite(greenLED, HIGH);

  else if (msg == "off2")
    digitalWrite(greenLED, LOW);

  else if (msg == "on3")
    digitalWrite(yellowLED, HIGH);

  else if (msg == "off3")
    digitalWrite(yellowLED, LOW);

  else if (msg == "on4")
    digitalWrite(whiteLED, HIGH);

  else if (msg == "off4")
    digitalWrite(whiteLED, LOW);
}

//================= MQTT Callback =================
void callback(char* topic,
              byte* payload,
              unsigned int length)
{
  String msg = "";

  for (int i = 0; i < length; i++)
  {
    msg += (char)payload[i];
  }

  msg.trim();

  Serial.print("Topic: ");
  Serial.println(topic);

  Serial.print("Message: ");
  Serial.println(msg);

  if (String(topic) == ledTopic)
  {
    controlLED(msg);
  }
  else if (String(topic) == lcdTopic)
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(msg);
  }
}

//================= Ultrasonic =================
float getDistance()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN,
                          HIGH,
                          30000);

  if (duration == 0)
    return -1;

  float distance =
      duration * 0.0343 / 2.0;

  return distance;
}

//================= Publish Sensor Data =================
void publishSensorData()
{
  if (millis() - lastSensorRead >= sensorInterval)
  {
    lastSensorRead = millis();

    float temperature =
        dht.readTemperature();

    float humidity =
        dht.readHumidity();

    float distance =
        getDistance();

    int gasValue =
        analogRead(GAS_PIN);

    if (isnan(temperature) ||
        isnan(humidity))
    {
      Serial.println("DHT Failed");
      return;
    }

    char tempString[10];
    char humidString[10];
    char distString[10];
    char gasString[10];

    dtostrf(temperature,6, 2,tempString);

    dtostrf(humidity,6, 2,humidString);

    dtostrf(distance,6, 2,distString);

    sprintf(gasString,"%d",gasValue);

    client.publish(pubTempTopic,tempString);

    client.publish(pubHumidTopic,humidString);

    client.publish(pubDistanceTopic,distString);

    client.publish(pubGasTopic,gasString);

    Serial.println("----------------");

    Serial.print("Temp: ");
    Serial.println(tempString);

    Serial.print("Humidity: ");
    Serial.println(humidString);

    Serial.print("Distance: ");
    Serial.println(distString);

    Serial.print("Gas: ");
    Serial.println(gasString);
  }
}

//================= Setup =================
void setup()
{
  Serial.begin(115200);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(whiteLED, OUTPUT);

  digitalWrite(redLED, LOW);
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(whiteLED, LOW);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  dht.begin();

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Factory");

  setup_wifi();

  client.setServer(
      mqtt_server,
      mqttPort);

  client.setCallback(callback);
}

//================= Loop =================
void loop()
{
  if (WiFi.status() != WL_CONNECTED)
  {
    setup_wifi();
  }

  if (!client.connected())
  {
    reconnect();
  }

  client.loop();

  publishSensorData();
}

