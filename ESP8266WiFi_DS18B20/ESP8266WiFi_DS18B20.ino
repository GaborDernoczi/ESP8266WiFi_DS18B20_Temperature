#include <OneWire.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS1 D1

const char* server = "api.thingspeak.com"; // Your domain

String ApiKey1 = "ZGZK23L7DZW64OGP";
String path1 = "/update?key=" + ApiKey1 + "&field1=";

OneWire oneWire1(ONE_WIRE_BUS1);

DallasTemperature DS18B20_1(&oneWire1);

const char* ssid = "HUAWEI-2.4G-7nGU";
const char* pass = "qhWAgt7b";

char temperatureString1[6];

int counter = 0;

void setup(void) {

  Serial.begin(115200);
  Serial.println("Start");

  WiFi.begin(ssid, pass);
  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.println("Connecting.....");
  }

  Serial.println("");
  Serial.print("Connected to "); 
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  DS18B20_1.begin();
 
}

float getTemperature1() {
  float temp1;
  do {
    DS18B20_1.requestTemperatures();
    temp1 = DS18B20_1.getTempCByIndex(0);
    delay(100);
  } while (temp1 == 85.0 || temp1 == (-127.0));
  return temp1;
}

void loop() {

  counter++;

  if (counter == 1000) {

    float temperature1 = getTemperature1();
    dtostrf(temperature1, 2, 2, temperatureString1);
    Serial.print("Temp1=  ");
    Serial.println(temperatureString1);
    Serial.print("\n\r");

    WiFiClient client;
    const int httpPort = 80;
    if (!client.connect(server, httpPort)) {
      Serial.println("connection failed");
      return;
    }

    String postStr = "api_key="+ApiKey1+"&field1="+temperatureString1;
    client.println("POST /update HTTP/1.1");
    client.println("Host: api.thingspeak.com");
    client.println("Connection: close");
    client.println("Content-Type: application/x-www-form-urlencoded");
    client.print("Content-Length: ");
    client.println(postStr.length());
    client.println();
    client.print(postStr);
    client.stop();

    Serial.print("Counter: ");
    Serial.println(counter);  
    Serial.println(postStr);                         
   }

   if (counter == 250000000) {
    Serial.print("Counter: ");
    Serial.println(counter);
    counter = 0;
  }
}

