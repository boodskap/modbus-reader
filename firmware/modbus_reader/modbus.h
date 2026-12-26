// Modbus RTU, reading only: the requests this file can build are function 3 (read holding registers)
// and function 4 (read input registers). It has no code that could write to a meter, on purpose.
// Nothing here needs the board, so it is tested on a computer: tests/run.sh
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace modbus {

// ---------- What to read ----------

// A register is chosen with one number, FTSAAAAA:
//   F      3 for a holding register, 4 for an input register
//   T      1 unsigned 16 bit, 2 signed 16 bit,
//          3 and 4 unsigned 32 bit, 5 and 6 signed 32 bit, 7 and 8 floating point 32 bit.
//          Of the 32 bit ones the odd number is for the high word first, the even one for the low word first.
//   S      0 as it is, 1 to 4 divided by 10, 100, 1000, 10000, 5 to 8 times 10, 100, 1000, 10000
//   AAAAA  the address that goes over the wire, 0 to 65535. "40001" in a manual is mostly address 0.
struct Choice {
  uint8_t function = 0;
  uint8_t type = 0;
  uint8_t scale = 0;
  uint16_t address = 0;
  uint8_t words() const { return type <= 2 ? 1 : 2; }
};

// False if the number doesn't make sense.
inline bool parseChoice(int32_t number, Choice& c) {
  if (number <= 0) return false;
  const int32_t address = number % 100000;
  c.scale = number / 100000 % 10;
  c.type = number / 1000000 % 10;
  const int32_t function = number / 10000000;
  if (function != 3 && function != 4) return false;
  if (c.type < 1 || c.type > 8 || c.scale > 8) return false;
  if (address + c.words() - 1 > 65535) return false;
  c.function = static_cast<uint8_t>(function);
  c.address = static_cast<uint16_t>(address);
  return true;
}

// ---------- On the wire ----------

inline uint16_t crc16(const uint8_t* data, size_t length) {
  uint16_t crc = 0xFFFF;
  while (length--) {
    crc ^= *data++;
    for (int i = 0; i < 8; i++) crc = crc & 1 ? (crc >> 1) ^ 0xA001 : crc >> 1;
  }
  return crc;
}

constexpr size_t REQUEST_BYTES = 8;

// Address 0 would speak to every device at once, so it is refused.
inline bool buildRequest(uint8_t device, const Choice& c, uint8_t (&out)[REQUEST_BYTES]) {
  if (device < 1 || device > 247 || (c.function != 3 && c.function != 4)) return false;
  out[0] = device;
  out[1] = c.function;
  out[2] = c.address >> 8;
  out[3] = c.address & 0xFF;
  out[4] = 0;
  out[5] = c.words();
  const uint16_t crc = crc16(out, 6);
  out[6] = crc & 0xFF;  // the check sum travels low byte first
  out[7] = crc >> 8;
  return true;
}

enum class Answer : uint8_t { kNotYet, kWhole, kRefused };

// Looks for the answer in everything received so far. Noise before it, or the reader's own request
// coming back, does no harm: only a run of bytes with the right device, function, length and check
// sum counts. kRefused: the meter answered that it has no such register.
inline Answer findAnswer(const uint8_t* got, size_t length, uint8_t device, const Choice& c, uint16_t (&words)[2]) {
  const uint8_t bytes = 2 * c.words();
  const size_t whole = 5u + bytes;
  for (size_t at = 0; at < length; at++) {
    const uint8_t* p = got + at;
    const size_t left = length - at;
    if (p[0] != device || left < 5) continue;
    if (p[1] == c.function && p[2] == bytes && left >= whole && crc16(p, whole - 2) == (p[whole - 2] | p[whole - 1] << 8)) {
      for (uint8_t w = 0; w < c.words(); w++) words[w] = static_cast<uint16_t>(p[3 + 2 * w] << 8 | p[4 + 2 * w]);
      return Answer::kWhole;
    }
    if (p[1] == (c.function | 0x80) && crc16(p, 3) == (p[3] | p[4] << 8)) return Answer::kRefused;
  }
  return Answer::kNotYet;
}

// ---------- What it means ----------

// The value with three decimals as a whole number, so 21.5 gives 21500. False if it does not fit into
// the report (beyond about 2.1 million) or is not a number: better no value than a wrong one.
inline bool toThousandths(const Choice& c, const uint16_t (&words)[2], int32_t& out) {
  static const double SCALES[] = {1, 0.1, 0.01, 0.001, 0.0001, 10, 100, 1000, 10000};
  double value = 0;
  if (c.type == 1) value = words[0];
  if (c.type == 2) value = static_cast<int16_t>(words[0]);
  if (c.type >= 3) {
    const bool highFirst = c.type & 1;
    const uint32_t bits = static_cast<uint32_t>(words[highFirst ? 0 : 1]) << 16 | words[highFirst ? 1 : 0];
    if (c.type <= 4) value = bits;
    if (c.type == 5 || c.type == 6) value = static_cast<int32_t>(bits);
    if (c.type >= 7) {
      float f;
      memcpy(&f, &bits, sizeof f);
      value = f;
    }
  }
  value = round(value * SCALES[c.scale] * 1000);
  if (!(value >= -2147483647.0 && value <= 2147483647.0)) return false;  // also catches "not a number"
  out = static_cast<int32_t>(value);
  return true;
}

// The speeds that the chip can make. Others would only be close, so they are refused.
inline bool knownBaud(int32_t baud) {
  static const int32_t KNOWN[] = {1200, 2400, 4800, 9600, 14400, 19200, 28800, 38400, 57600, 76800, 115200};
  for (const int32_t k : KNOWN) if (k == baud) return true;
  return false;
}

}  // namespace modbus
