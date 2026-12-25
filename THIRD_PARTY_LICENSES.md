# Third-party licenses

Most of this repository is code from other projects. Each part keeps its own
license and copyright headers. The full texts are in
[`extras/licenses/`](extras/licenses/).

## Bundled projects

| Project | Author | License | Where |
| --- | --- | --- | --- |
| [RadioLib](https://github.com/jgromes/RadioLib) 7.8.1 | Jan Gromeš and contributors | [MIT](extras/licenses/RadioLib-license.txt) | `src/` except `LoRa.*`, `LocalPacket.h` and `API.md`; `examples/` except the `LoRa*` and `LocalNetwork_*` sketches at the root. Some files inside have other licenses, see below. |
| [arduino-LoRa](https://github.com/sandeepmistry/arduino-LoRa) | Sandeep Mistry | [MIT](extras/licenses/arduino-LoRa-LICENSE) | `src/LoRa.h`, `src/LoRa.cpp`, `src/API.md`, the `LoRa*` sketches at the root of `examples/` (not the `LoRaWAN/` folder) |
| [LoRaMac-node](https://github.com/Lora-net/LoRaMac-node) | Semtech, STACKFORCE | [Revised BSD](extras/licenses/LoRaMac-node-LICENSE) | `extras/mac/`, reference only, never compiled |

## Files inside RadioLib with their own license

| Files | Origin | License |
| --- | --- | --- |
| `src/protocols/SSDV/*` | derived from [ssdv](https://github.com/fsphil/ssdv), copyright 2011-2016 Philip Heron | [GPL-3.0](extras/licenses/GPL-3.0.txt) |
| `src/utils/ReedSolomon.*` | copyright 2003, 2004 Phil Karn, KA9Q; changed by Philip Heron | LGPL. The files name no version; the [LGPL-2.1 text](extras/licenses/LGPL-2.1.txt) is included. |
| `src/modules/SX126x/SX126x_LR_FHSS.cpp`, `src/utils/ConvCode.h` | adapted from [SWDM001](https://github.com/Lora-net/SWDM001), copyright 2021 Semtech | [Clear BSD](extras/licenses/Semtech-Clear-BSD.txt) |
| `src/modules/LR11x0/firmware/*` | radio firmware images, copyright 2022, 2023 and 2026 Semtech | [Clear BSD](extras/licenses/Semtech-Clear-BSD.txt) |
| `src/modules/SX126x/patches/SX126x_patch_scan.h` | from [sx1302_hal](https://github.com/Lora-net/sx1302_hal), copyright 2019 Semtech | [BSD 3-clause](extras/licenses/Semtech-sx1302_hal-LICENSE.txt) |
| `src/modules/SX126x/STM32WLx.*`, `src/hal/Stm32duino/Stm32wlHal.*` | copyright 2018 Jan Gromeš, 2022 STMicroelectronics | [MIT](extras/licenses/STMicroelectronics-MIT.txt) |

### SSDV is GPL

`RadioLib.h` includes the SSDV protocol by default. Firmware that uses it and
that you distribute has to meet the terms of the GPL-3.0. If you do not need
SSDV, leave it out of the build by adding this line to `src/BuildOptUser.h`:

```cpp
#define RADIOLIB_EXCLUDE_SSDV (1)
```

Sketches that only include `LoRa.h` and `LocalPacket.h`, such as
`LocalNetwork_Node` and `LocalNetwork_Gateway`, do not use SSDV.

## Original to this repository

`src/LocalPacket.h`, `examples/LocalNetwork_*`, `extras/tests/`, `docs/` and the
library metadata are MIT, see [`LICENSE`](LICENSE).
