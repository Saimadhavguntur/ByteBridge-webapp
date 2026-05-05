#include <WiFi.h>
#include <esp_now.h>

typedef struct struct_message {
  char from[32];
  char to[32];
  char message[180]; 
} struct_message;

struct_message myData;

void printMAC() {
  Serial.print("Gateway MAC: ");
  Serial.println(WiFi.macAddress());
}

bool parseMacAddress(const char* macStr, uint8_t* mac) {
  int values[6];
  if (sscanf(macStr, "%x:%x:%x:%x:%x:%x", &values[0], &values[1], &values[2], &values[3], &values[4], &values[5]) == 6) {
    for (int i = 0; i < 6; ++i) mac[i] = (uint8_t) values[i];
    return true;
  }
  return false;
}

String getValue(String data, String key) {
  int start = data.indexOf(key + ":");
  if (start == -1) return "";
  start += key.length() + 1;
  int end = data.indexOf(";", start);
  if (end == -1) end = data.length();
  return data.substring(start, end);
}

void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len < sizeof(struct_message)) return;
  struct_message incoming;
  memcpy(&incoming, data, sizeof(incoming));

  Serial.println("\n<<INCOMING>>");
  Serial.print("FROM: "); Serial.println(incoming.from);
  Serial.print("TO:   "); Serial.println(incoming.to);
  Serial.print("MSG:  "); Serial.println(incoming.message);
  Serial.println("<<END>>");
}

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("STATUS: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "SENT" : "FAIL");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  delay(200);
  printMAC();
  if (esp_now_init() != ESP_OK) return;
  esp_now_register_recv_cb(OnDataRecv);
  esp_now_register_send_cb(OnDataSent);
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() == 0) return;

    String to = getValue(input, "TO");
    String msg = getValue(input, "MSG");
    if (msg == "") return;

    // USE PHYSICAL MAC INSTEAD OF NICKNAME
    strncpy(myData.from, WiFi.macAddress().c_str(), sizeof(myData.from));
    strncpy(myData.to, to.c_str(), sizeof(myData.to));
    strncpy(myData.message, msg.c_str(), sizeof(myData.message));

    uint8_t targetMac[6];
    if (parseMacAddress(myData.to, targetMac)) {
      esp_now_peer_info_t peerInfo = {};
      memcpy(peerInfo.peer_addr, targetMac, 6);
      peerInfo.channel = 0;
      peerInfo.encrypt = false;
      if (!esp_now_is_peer_exist(targetMac)) esp_now_add_peer(&peerInfo);
      esp_now_send(targetMac, (uint8_t *) &myData, sizeof(myData));
    } else {
      esp_now_send(NULL, (uint8_t *) &myData, sizeof(myData));
    }
  }
}
