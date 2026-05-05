# ⚡ ByteBridge

ByteBridge is a decentralized, offline messaging system that allows you to communicate across a mesh network of ESP32 and ESP8266 devices using the **ESP-NOW** protocol. It includes a premium Web Console for real-time interaction via your browser.

![ByteBridge Console](https://img.shields.io/badge/Interface-Web%20Serial-00d4ff?style=for-the-badge)
![Protocol](https://img.shields.io/badge/Protocol-ESP--NOW-00e676?style=for-the-badge)
![Identity](https://img.shields.io/badge/Identity-Hardware%20MAC-ffad2e?style=for-the-badge)

---

## 🚀 Features

- **Decentralized Messaging**: No Wi-Fi or Internet required. Uses ESP-NOW (2.4GHz) for direct peer-to-peer communication.
- **Web Console**: Modern, glassmorphic UI built with HTML5 and Vanilla CSS. No installation required (runs in Chrome/Edge).
- **Auto-Discovery**: The console automatically detects your hardware MAC address and identifies incoming messages from unknown nodes.
- **Hybrid Support**: Works seamlessly with both ESP32 (Gateway) and ESP8266 (Nodes).
- **Smart Routing**: Support for both targeted (Private) and Broadcast messages.

---

## 🛠️ Setup Instructions

### 1. Hardware Requirements
- **Gateway**: 1x ESP32 (recommended) or ESP8266.
- **Nodes**: Any number of ESP8266 or ESP32 devices.
- **PC**: Chrome or Edge browser (required for Web Serial API).

### 2. Firmware Installation
1. Open the Arduino IDE.
2. Ensure you have the `ESP32` or `ESP8266` board support installed.
3. Flash the **Gateway Code** to the device connected to your PC.
4. Flash the **Node Code** to your remote devices.
5. **Note**: Ensure all devices use the same `struct_message` size (Message buffer: 180 bytes).

### 3. Launching the Console
1. Open `bytebridge-console.html` in your browser.
2. Click **Select Port & Connect**.
3. Choose the COM port of your Gateway device.
4. Your **Hardware MAC** will appear in the sidebar automatically.

---

## 📡 Communication Protocol

### Serial (PC <-> Gateway)
The system uses a tagged protocol to ensure reliable parsing in the browser:

**Incoming (from Mesh to PC):**
```text
<<INCOMING>>
FROM: [SENDER_MAC]
TO:   [RECEIVER_MAC]
MSG:  [MESSAGE_TEXT]
<<END>>
```

**Outgoing (from PC to Mesh):**
```text
FROM:[MY_MAC];TO:[TARGET_MAC];MSG:[TEXT]\n
```

### ESP-NOW Payload
```cpp
typedef struct struct_message {
  char from[32];    // Sender identity (MAC)
  char to[32];      // Target identity (MAC or FF:FF:FF:FF:FF:FF)
  char message[180]; // Actual text (Max 180 chars)
} struct_message;
```

---

## 📖 Troubleshooting

- **Messages not appearing?**
  - Ensure all devices are flashed with the latest code (check for `<<INCOMING>>` tags).
  - Verify that the `struct_message` size is identical across all devices.
  - Check the **Raw Log** in the sidebar for diagnostic messages.
- **Framing Error on Boot?**
  - This is normal for ESP8266. It outputs bootloader data at 74880 baud. The console will sync once the device reaches `setup()`.
- **Browser Compatibility?**
  - You **must** use a browser that supports the Web Serial API (Chrome, Edge, or Opera). Firefox and Safari are not supported.

---

## ⚖️ License
MIT License - Copyright (c) 2026 ByteBridge Team.
