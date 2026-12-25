# LoRaMac-node MAC sources (reference only)

A copy of [`LoRaMac-node/src/mac`](https://github.com/Lora-net/LoRaMac-node) by
Semtech and STACKFORCE: the LoRaWAN Class A/B/C MAC layer, its regions, crypto,
parser, serializer and MAC commands. The files keep their
copyright headers.

## Why it is under `extras/`

Arduino compiles every `.c` and `.cpp` file under `src/` and ignores `extras/`.
`LoRaMac.c` cannot be compiled here, because it needs parts of LoRaMac-node that
this repository does not include:

- `radio.h` and the Semtech radio drivers (`src/radio/`)
- `utilities.h`, `timer.h`, `systime.h`, `delay.h` (`src/system/`)
- a board layer (`boards/`)

## Using it in a product

You would have to port it:

1. Copy `src/radio/` and `src/system/` from LoRaMac-node.
2. Write the board layer for your target: GPIO, SPI, timers, delays, system time.
3. Provide the pin mapping for your radio.

For LoRaWAN on Arduino without a port, use the sketches in
[`examples/LoRaWAN/`](../../examples/LoRaWAN/), which use RadioLib.

## License

Revised BSD, see [`../licenses/LoRaMac-node-LICENSE`](../licenses/LoRaMac-node-LICENSE).
