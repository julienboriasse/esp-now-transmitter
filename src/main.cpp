#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <ArduinoJson.h>

// Receiver MAC address
uint8_t receiverAddress[] = {0xCC, 0xBA, 0x97, 0x16, 0x2A, 0xF8};

// Data structure to send
typedef struct {
  char message[250];
} Message;

Message data;

void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Last Packet Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setup() {
  Serial.begin(115200);
  delay(5000);  // 5 second delay before starting
  
  Serial.println("ESP-NOW Transmitter Starting");
  
  WiFi.mode(WIFI_STA);
  
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  esp_now_register_send_cb(onDataSent);
  
  // Register peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
  
  Serial.println("Peer added successfully");
}

void loop() {
  // Create JSON document
  StaticJsonDocument<200> doc;
  doc["latitude"] = 51.6416;
  doc["longitude"] = -74.2531;
  doc["timestamp"] = 1733308800;
  
  // Serialize JSON to string
  serializeJson(doc, data.message, sizeof(data.message));
  
  Serial.print("Sending: ");
  Serial.println(data.message);
  
  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *) &data, sizeof(data));
  
  if (result == ESP_OK) {
    Serial.println("Message sent successfully");
  } else {
    Serial.println("Error sending message");
  }
  
  delay(2000);  // Send every 2 seconds
}