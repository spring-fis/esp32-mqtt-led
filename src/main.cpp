#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

//  Wifi
const char* ssid = "Android";
const char* password = "mahesa1111";

// Mqtt
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* sub_led = "esp32/led";
const char* pub_status = "esp32/status";

// led
int led = 18;

// membuat object wifi dan mqtt 
WiFiClient espClient;
PubSubClient client(espClient);

// function connect wifi 
void setup_wifi(){
  Serial.println();
  Serial.print("Menghubungan ke wifi");
  WiFi.begin(ssid, password);

  // menuggu sampai terdeteksi
  while(WiFi.status() != WL_CONNECTED){
    delay(5000);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Wifi Terhubung");
  Serial.println(WiFi.localIP());
}

// function connect Mqtt 
void reconnect(){
  // loop samapi mqtt terkonek
  while(!client.connected()) {
    Serial.print("Mengubungan MQTT ...");

    // client ID unik 
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);

    // connect ke broker 
    if (client.connect(clientId.c_str())){

      Serial.println("Terhubung");

      // subscribe topic
      client.subscribe(sub_led);
    } else {
      Serial.print("Gagal, rc=");
      Serial.println(client.state());

      Serial.println("Coba lagi 5 detik");

      delay(5000);
    }
  }
}

// function data masuk 
void callback(char* topic, byte* message, unsigned int length) {

  Serial.print("Pesan masuk di topic: ");
  Serial.println(topic);

  String pesan;

  for (int i = 0; i < length; i++) {
    pesan += (char)message[i];
  }

  Serial.print("Isi pesan: ");
  Serial.println(pesan);

  // Kontrol LED
  if (pesan == "ON") {
    digitalWrite(led, HIGH);
    Serial.println("LED NYALA");
    // untuk mempublish data
    client.publish(pub_status, "LED NYALA");
  }

  else if (pesan == "OFF") {
    digitalWrite(led, LOW);
    Serial.println("LED MATI");
    // untuk mempublish data
    client.publish(pub_status, "LED MATI");
  }
}

void setup() {
  Serial.begin(115200);

  // set led
  pinMode(led, OUTPUT);

  setup_wifi();

  // Set broker MQTT
  client.setServer(mqtt_server, 1883);

  // function callback 
  client.setCallback(callback);
}

void loop() {
  // jika   MQTT terputus reconnct
  if (!client.connected()){
    reconnect();
  }

  // menjaga koneksi MQTT
  client.loop(); // mengecek apakah ada pesan di broker
}

