/*
 * Host stand-in for the LoRa class. The node writes each frame as a hex line
 * to the file named by LORA_AIR, the gateway reads that file. A line is
 * "<rssi> <snr> <hex bytes>". No radio behaviour is modelled.
 * SPDX-License-Identifier: MIT
 */
#ifndef LORALOCAL_HOST_LORA_H
#define LORALOCAL_HOST_LORA_H

#include "Arduino.h"

struct HostLoRa {
  uint8_t data[255];
  int size = 0, pos = 0, rssi = 0;
  float snr = 0;
  std::FILE* air = nullptr;

  int begin(long) {
    const char* path = std::getenv("LORA_AIR");
    air = path ? std::fopen(path, HOST_AIR_MODE) : nullptr;
    return air != nullptr;
  }
  void setSpreadingFactor(int) {}
  void setSignalBandwidth(long) {}
  void setTxPower(int) {}
  void enableCrc() {}

  int beginPacket() { size = 0; return 1; }
  size_t write(const uint8_t* bytes, size_t count) {
    for (size_t i = 0; i < count; i++) data[size++] = bytes[i];
    return count;
  }
  int endPacket() {
    std::fprintf(air, "-95 7.5 ");
    for (int i = 0; i < size; i++) std::fprintf(air, "%02X", data[i]);
    std::fprintf(air, "\n");
    std::fflush(air);
    return 1;
  }

  int parsePacket() {
    char hex[512];
    if (std::fscanf(air, "%d %f %511s", &rssi, &snr, hex) != 3) std::exit(0);
    size = pos = 0;
    unsigned byte;
    for (const char* p = hex; std::sscanf(p, "%2x", &byte) == 1; p += 2) {
      data[size++] = (uint8_t)byte;
    }
    return size;
  }
  int available() { return size - pos; }
  int read() { return data[pos++]; }
  int packetRssi() { return rssi; }
  float packetSnr() { return snr; }
};
static HostLoRa LoRa;

#endif
