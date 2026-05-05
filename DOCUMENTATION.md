# ByteBridge Technical Documentation

This document provides a deep dive into the technical implementation of the ByteBridge messaging system.

## 1. System Architecture

ByteBridge follows a **Hub-and-Spoke** topology where one device (the Gateway) is connected via Serial to a PC, and multiple remote devices (Nodes) communicate with the Gateway and each other via ESP-NOW.

```mermaid
graph TD
    PC[Web Console / Chrome] <-->|Web Serial API| GW[ESP32 Gateway]
    GW <-->|ESP-NOW| N1[ESP8266 Node A]
    GW <-->|ESP-NOW| N2[ESP8266 Node B]
    N1 <-->|ESP-NOW| N2
```

## 2. Protocol Specifications

### ESP-NOW Packet Structure
The hardware-level communication uses a fixed-size C-struct to ensure binary compatibility across platforms.

| Field | Type | Size | Description |
| :--- | :--- | :--- | :--- |
| `from` | `char[32]` | 32 bytes | Hardware MAC of the sender. |
| `to` | `char[32]` | 32 bytes | Hardware MAC of the target or `FF:FF:FF:FF:FF:FF` for Broadcast. |
| `message` | `char[180]` | 180 bytes | The null-terminated message string. |

**Total Size**: 244 bytes (Fits safely within the 250-byte ESP-NOW limit).

### Web Console Parsing Logic
The Web Console (`bytebridge-console.html`) handles Serial data using a chunk-based buffer. It is designed to be resilient against fragmented data.

1. **Markers**: It looks for `<<INCOMING>>` and `<<END>>` delimiters.
2. **Reconstruction**: It extracts the block and "deep cleans" the fields (removing whitespace/newlines from MACs) to reconstruct data that was split across Serial chunks.
3. **Smart Match**: It associates messages with contacts by checking both the `mac` and `name` fields in the local contact list.

## 3. Firmware Logic

### Gateway (ESP32)
- **Serial Listener**: Parses incoming strings using `;` as a delimiter.
- **Peer Management**: Automatically registers a target MAC as an ESP-NOW peer if it is not already in the list before sending.
- **Serial Output**: Wraps all received ESP-NOW packets in `<<INCOMING>>` tags for the Web Console.

### Node (ESP8266)
- **Combo Role**: Sets `ESP_NOW_ROLE_COMBO` to allow simultaneous sending and receiving.
- **Broadcast Support**: Pre-registers the `FF:FF:FF:FF:FF:FF` address in `setup()` to allow immediate broadcast availability.
- **Identity Hardcoding**: Hardcodes the `from` field to `WiFi.macAddress()` to prevent identity spoofing.

## 4. UI/UX Implementation

The Web Console uses a custom CSS variables system for theming:
- **Glassmorphism**: Backdrop filters and semi-transparent backgrounds.
- **Micro-animations**: Transition effects for message entry and contact selection.
- **State Management**: Uses `localStorage` to persist contacts across sessions.

## 5. Security Considerations

- **No Encryption**: Current version transmits in plain text. For production use, implement `AES-128` or use ESP-NOW's built-in encryption layer.
- **Hardware Binding**: Identity is tied to the physical MAC address of the chip, making it harder (though not impossible) to forge sender IDs.

---

*Last Updated: May 2026*
