<p align="center">
  <img src="docs/images/logo.png" alt="LoRa Local Network logo" width="96" />
</p>

# LoRa Local Network

[![CI](https://github.com/qalvinahmad/LoRa-wan/actions/workflows/ci.yml/badge.svg)](https://github.com/qalvinahmad/LoRa-wan/actions/workflows/ci.yml)

An Arduino library for small sensor networks over LoRa radio, without internet or Wi-Fi. A node sends a 9-byte frame with temperature, humidity and battery level. A gateway checks each frame and prints it as one line of JSON on its serial port.

<p align="center">
  <img src="docs/images/simulation.png" alt="Node and gateway output from the host simulation" width="720" />
</p>

The picture shows real output of both sketches, run on a computer by `extras/tests/simulate.sh`. Frames pass through a file there, so RSSI and SNR are fixed test values and not radio measurements.

## Preview

| | | |
|---|---|---|
| <img src="assets/previews/preview-1.png" alt="LoRa Local Network preview 1" /> | <img src="assets/previews/preview-2.png" alt="LoRa Local Network preview 2" /> | <img src="assets/previews/preview-3.png" alt="LoRa Local Network preview 3" /> |
| <img src="assets/previews/preview-4.png" alt="LoRa Local Network preview 4" /> | <img src="assets/previews/preview-5.png" alt="LoRa Local Network preview 5" /> | <img src="assets/previews/preview-6.png" alt="LoRa Local Network preview 6" /> |

[Watch the promo video](assets/demo.mp4)

## LoRa or LoRaWAN?

The two are different, and despite its name this repository is mainly about the first:

- **LoRa** is the radio modulation. The node and gateway examples here talk directly to each other with their own small protocol. There is no network server.
- **LoRaWAN** is a network protocol on top of LoRa, used by The Things Network and ChirpStack. The LocalNetwork examples do not speak it. For a LoRaWAN device, use the bundled RadioLib sketches in [`examples/LoRaWAN`](examples/LoRaWAN).

## What is original and what is bundled

Original to this repository:

- [`src/LocalPacket.h`](src/LocalPacket.h), the frame codec
- [`LocalNetwork_Node`](examples/LocalNetwork_Node) and [`LocalNetwork_Gateway`](examples/LocalNetwork_Gateway)
- the tests in [`extras/tests`](extras/tests) and the guides in [`docs`](docs)

Everything that drives a radio is the work of others, bundled so that one install is enough:

| Project | Author | License | Use |
| --- | --- | --- | --- |
| [arduino-LoRa](https://github.com/sandeepmistry/arduino-LoRa) | Sandeep Mistry | MIT | `#include <LoRa.h>`, SX127x only, used by the LocalNetwork sketches |
| [RadioLib](https://github.com/jgromes/RadioLib) 7.8.1 | Jan Gromeš and contributors | MIT, with some files under other licenses | `#include <RadioLib.h>`, SX126x, SX127x, SX128x, LR11x0, CC1101 and more, plus LoRaWAN |
| [LoRaMac-node](https://github.com/Lora-net/LoRaMac-node) | Semtech, STACKFORCE | Revised BSD | reference source in `extras/mac`, never compiled |

RadioLib includes an SSDV protocol that is GPL-3.0. Read [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) before you distribute firmware that includes `RadioLib.h`.

## Install

The library is not in the Arduino Library Manager or the PlatformIO registry. Install it from GitHub.

**Arduino IDE:** download the repository as a ZIP, then use *Sketch > Include Library > Add .ZIP Library*.

**PlatformIO:**

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps =
    https://github.com/qalvinahmad/LoRa-wan.git
```

Remove any separately installed `LoRa` or `RadioLib` library first, because the header names are the same.

## Quick start

You need two boards, each with an SX1276 or SX1278 module and an antenna. Do not transmit without an antenna, and power the module from 3.3 V.

1. Wire each module. The pins for ESP32, Uno and ESP8266 are in [docs/HARDWARE.md](docs/HARDWARE.md).
2. Set `LORA_FREQ` in both sketches to a frequency that is legal where you are.
3. Upload `LocalNetwork_Node` to one board and `LocalNetwork_Gateway` to the other.
4. Open the gateway's serial monitor at 115200 baud.

The node sends simulated values until you replace `readTemperatureTenths()` and `readHumidityTenths()` with your sensor code.

## The frame

| Bytes | Field | Type | Range |
| --- | --- | --- | --- |
| 0 | node id | u8 | 1 to 254 |
| 1 | destination id | u8 | 1 to 255, where 255 is broadcast |
| 2-3 | counter | u16 | 0 to 65535 |
| 4-5 | temperature x 10 | i16 | -400 to 850 |
| 6-7 | humidity x 10 | u16 | 0 to 1000 |
| 8 | battery % | u8 | 0 to 100 |

Multi-byte fields are big-endian. `encode()` and `decode()` reject values outside these ranges.

```cpp
#include <LocalPacket.h>
using namespace loralocal;

Packet p;
p.nodeId = 1;
p.destId = 0xFF;
p.counter = 12;
p.temperatureX10 = 284;  // 28.4 °C
p.humidityX10 = 720;     // 72.0 %
p.battery = 84;

uint8_t frame[kPacketSize];
if (encode(p, frame)) {
  LoRa.beginPacket();
  LoRa.write(frame, kPacketSize);
  LoRa.endPacket();
}
```

The full specification, air times and JSON format are in [docs/PROTOCOL.md](docs/PROTOCOL.md).

## Limits

- Frames are not encrypted or authenticated. Anyone nearby can read or forge them, so do not control locks or machines with this.
- There are no acknowledgements or retries. A lost frame is lost, and the counter shows the gap.
- The gateway writes to its serial port only. Sending the data to MQTT, a database or a dashboard is up to you.
- `<LoRa.h>` supports the SX127x family only. For an SX1262, use RadioLib.
- Range depends on antenna, terrain and settings. This project has no measured range figures.

## Tests

```sh
extras/tests/run.sh        # frame codec, 86 checks
extras/tests/simulate.sh   # both sketches, node to gateway
```

Both need only `g++`. CI runs them and compiles the two sketches for Arduino Uno and ESP32.

## Documentation

- [Getting started](docs/GETTING_STARTED.md)
- [Protocol](docs/PROTOCOL.md)
- [Hardware and wiring](docs/HARDWARE.md)
- [Choosing between LoRa.h, RadioLib and LoRaMac-node](docs/API_CHOICE.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)
- [Changelog](CHANGELOG.md): what changed and when

## Ideas for later

None of these exist yet: acknowledgements, payload encryption, an MQTT gateway, node registration, deep-sleep examples.

## Tech stack

C++ · Arduino · ESP32 · LoRa · RadioLib · GitHub Actions

## How it works

```text
sensor → node → 9-byte frame → LoRa radio → gateway → check → one line of JSON
```

1. The node reads its values and packs them into a fixed 9-byte frame. Values outside the allowed range are refused before sending.
2. The radio adds a checksum and sends the frame. A frame that arrives damaged is dropped.
3. The gateway checks the length and the range of every field, then checks whether the frame is addressed to it.
4. A valid frame is printed as one line of JSON on the serial port, together with signal strength, for a computer to read.

The frame format is described field by field in [PROTOCOL.md](docs/PROTOCOL.md).

## License

The original code is MIT, see [LICENSE](LICENSE). Bundled code keeps its own licenses, listed in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).
