#!/bin/sh
# Run the node and gateway sketches on the host and pass the frames between
# them through a file. Checks the sketch logic, not the radio.
set -e
cd "$(dirname "$0")"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
export LORA_AIR="$TMP/air"

build() {  # sketch, fopen mode, loops
  g++ -std=c++11 -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable \
    -I host -I ../../src -DHOST_SKETCH="\"../../../examples/$1/$1.ino\"" \
    -DHOST_AIR_MODE="\"$2\"" -DHOST_LOOPS="$3" host/main.cpp -o "$TMP/$1"
}
build LocalNetwork_Node w 5
build LocalNetwork_Gateway r 1000

echo "--- node ---"
"$TMP/LocalNetwork_Node"
# A truncated frame, and one addressed to another gateway (0x22).
echo "-101 3.2 01FF0102" >> "$LORA_AIR"
echo "-101 -0.5 0122000100C8020850" >> "$LORA_AIR"
echo "--- gateway ---"
"$TMP/LocalNetwork_Gateway" | tee "$TMP/out"

fail() { echo "FAIL: $1"; exit 1; }
[ "$(grep -c '^{"node":1,"dest":255,' "$TMP/out")" = 5 ] || fail "expected 5 decoded frames"
grep -qxF '{"bad":true,"len":4,"rssi":-101,"snr":3.2}' "$TMP/out" || fail "bad-frame line"
[ "$(grep -c '^{' "$TMP/out")" = 6 ] || fail "frame for another gateway was not ignored"
echo "simulation ok"
