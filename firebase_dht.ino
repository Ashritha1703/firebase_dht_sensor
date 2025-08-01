#include <ESP8266WiFi.h>
#include <Firebase_ESP_Client.h>
#include "DHT.h"
#define WIFI_SSID "aaaa"
#define WIFI_PASSWORD "123456789"
#define FIREBASE_HOST "https://dht-sensor-fbc0a-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define FIREBASE_AUTH "AIzaSyBqzBSO_ATw1Xz0CBujJJTbQ9iB6RETKY"
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN,DHTTYPE);
FirebaseData FirebaseData;
FirebaseConfig config;
FirebaseAuth auth;
void setup(){
Serial.begin(115200);
WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
Serial.print("Connecting to WiFi");
while(WiFi.status()!=WL_CONNECTED){
delay(500);
Serial.print(".");
}
Serial.println("nConnected to WiFi");
config.host=FIREBASE_HOST;
config.signer.tokens.legacy_token=FIREBASE_AUTH;
Firebase.begin(&config,&auth);
Firebase.reconnectWiFi(true);
dht.begin();
}
void loop() {
float temp = dht.readTemperature();
float hum =dht.readHumidity();
if(isnan(temp)||isnan(hum)){
  Serial.println("Failed to read from DHT sensor!");
  return;
}
Serial.print("Temperature");
Serial.println(temp);
Serial.print("Humidity:");
Serial.println(hum);
if(Firebase.RTDB.setFloat(&FirebaseData,"/temperature",temp)){
Serial.println("Temperature sent.");
}else{
Serial.println(FirebaseData.errorReason());
}
if(Firebase.RTDB.setFloat(&FirebaseData,"/humidity",hum)){
Serial.println("Humidity sent.");
}else{
Serial.println(FirebaseData.errorReason());
}
delay(5000);
}