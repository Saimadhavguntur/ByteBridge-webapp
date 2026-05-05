#include <ESP8266WiFi.h>
#include <espnow.h>

typedef struct struct_message {
  char from[32];
  char to[32];
  char message[180]; 
} struct_message;

struct_message incomingData;
struct_message outgoingData;
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

String getValue(String data, String key) {
  int start = data.indexOf(key + ":");
  if (start == -1) return "";
  start += key.length() + 1;
  int end = data.indexOf(";", start);
  if (end == -1) end = data.length();
  return data.substring(start, end);
}

void OnDataRecv(uint8_t *mac, uint8_t *data, uint8_t len) {
  int safeLen = (len < sizeof(incomingData)) ? len : sizeof(incomingData);
  memcpy(&incomingData, data, safeLen);

  // Web Console Tags
  Serial.println("\n<<INCOMING>>");
  Serial.print("FROM: "); Serial.println(incomingData.from);
  Serial.print("TO:   "); Serial.println(incomingData.to);
  Serial.print("MSG:  "); Serial.println(incomingData.message);
  Serial.println("<<END>>");
  
  // ACK logic removed as requested
}

void OnDataSent(uint8_t *mac, uint8_t sendStatus) {
  Serial.print("STATUS: ");
  Serial.println(sendStatus == 0 ? "SENT" : "FAIL");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.print("Gateway MAC: "); Serial.println(WiFi.macAddress());

  if (esp_now_init() != 0) return;
  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);
  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_COMBO, 0, NULL, 0);
  esp_now_register_recv_cb(OnDataRecv);
  esp_now_register_send_cb(OnDataSent);
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() == 0) return;

    String toStr  = getValue(input, "TO");
    String msgStr = getValue(input, "MSG");
    if (msgStr == "") return;

    strcpy(outgoingData.from, WiFi.macAddress().c_str());
    if (toStr != "") strcpy(outgoingData.to, toStr.c_str());
    else strcpy(outgoingData.to, "FF:FF:FF:FF:FF:FF");
    
    strncpy(outgoingData.message, msgStr.c_str(), sizeof(outgoingData.message));

    uint8_t targetMac[6];
    int v[6];
    if (sscanf(outgoingData.to, "%x:%x:%x:%x:%x:%x", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) == 6) {
      for (int i=0; i<6; i++) targetMac[i] = (uint8_t)v[i];
      if (!esp_now_is_peer_exist(targetMac)) esp_now_add_peer(targetMac, ESP_NOW_ROLE_COMBO, 0, NULL, 0);
      esp_now_send(targetMac, (uint8_t *) &outgoingData, sizeof(outgoingData));
    } else {
      esp_now_send(broadcastAddress, (uint8_t *) &outgoingData, sizeof(outgoingData));
    }
  }
}
