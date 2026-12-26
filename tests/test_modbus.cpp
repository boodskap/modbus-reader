// Tests modbus.h on a computer: tests/run.sh
#include "../firmware/modbus_reader/modbus.h"

#include <cstdio>
#include <vector>

using namespace modbus;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static Choice pick(int32_t n) {
  Choice c;
  CHECK(parseChoice(n, c));
  return c;
}
static bool refused(int32_t n) { Choice c; return !parseChoice(n, c); }
static int32_t value(int32_t n, uint16_t a, uint16_t b = 0) {
  const uint16_t w[2] = {a, b};
  int32_t v = 0;
  CHECK(toThousandths(pick(n), w, v));
  return v;
}
static bool tooBig(int32_t n, uint16_t a, uint16_t b) {
  const uint16_t w[2] = {a, b};
  int32_t v = 0;
  return !toThousandths(pick(n), w, v);
}

int main() {
  // The number that chooses a register
  const Choice c = pick(47212345);
  CHECK(c.function == 4 && c.type == 7 && c.scale == 2 && c.address == 12345 && c.words() == 2);
  CHECK(pick(31000000).address == 0 && pick(31000000).words() == 1);
  for (int32_t bad : {0, -1, 1, 21000000, 51000000, 30000000, 39000000, 31900000, 31065536, 33065535}) CHECK(refused(bad));
  CHECK(!refused(31065535) && !refused(33065534));

  // The example in the Modbus documents: device 1, read holding registers, address 0, one register
  uint8_t r[REQUEST_BYTES];
  CHECK(buildRequest(1, pick(31000000), r));
  const uint8_t known[] = {1, 3, 0, 0, 0, 1, 0x84, 0x0A};
  CHECK(!memcmp(r, known, sizeof known));
  CHECK(!buildRequest(0, pick(31000000), r) && !buildRequest(248, pick(31000000), r));
  Choice write;  // whatever the caller does, nothing but functions 3 and 4 goes out
  write.type = 1;
  for (int f = 0; f < 256; f++) {
    write.function = static_cast<uint8_t>(f);
    CHECK(buildRequest(1, write, r) == (f == 3 || f == 4));
  }

  // Answers
  uint16_t w[2] = {0, 0};
  std::vector<uint8_t> a = {1, 3, 2, 0x08, 0xFC};
  uint16_t crc = crc16(a.data(), a.size());
  a.push_back(crc & 0xFF);
  a.push_back(crc >> 8);
  const Choice one = pick(31000000);
  CHECK(findAnswer(a.data(), a.size(), 1, one, w) == Answer::kWhole && w[0] == 2300);
  for (size_t n = 0; n < a.size(); n++) CHECK(findAnswer(a.data(), n, 1, one, w) == Answer::kNotYet);
  CHECK(findAnswer(a.data(), a.size(), 2, one, w) == Answer::kNotYet);                // another device
  CHECK(findAnswer(a.data(), a.size(), 1, pick(41000000), w) == Answer::kNotYet);     // another function
  CHECK(findAnswer(a.data(), a.size(), 1, pick(33000000), w) == Answer::kNotYet);     // another length
  for (size_t i = 0; i < a.size(); i++) for (int bit = 0; bit < 8; bit++) {            // one wrong bit
    std::vector<uint8_t> b = a;
    b[i] ^= 1 << bit;
    CHECK(findAnswer(b.data(), b.size(), 1, one, w) == Answer::kNotYet);
  }
  std::vector<uint8_t> noisy = {0x00, 0x01, 0x03, 0xFF, 1, 3, 0, 0, 0, 1, 0x84, 0x0A};  // noise, then our own request
  noisy.insert(noisy.end(), a.begin(), a.end());
  w[0] = 0;
  CHECK(findAnswer(noisy.data(), noisy.size(), 1, one, w) == Answer::kWhole && w[0] == 2300);
  uint8_t no[5] = {1, 0x83, 2};
  crc = crc16(no, 3);
  no[3] = crc & 0xFF;
  no[4] = crc >> 8;
  CHECK(findAnswer(no, 5, 1, one, w) == Answer::kRefused);

  // Values
  CHECK(value(31000000, 2300) == 2300000);
  CHECK(value(31100000, 2301) == 230100);
  CHECK(value(31400000, 5) == 1);                       // 0.0005 rounds to 0.001
  CHECK(value(31000000, 65535) == 65535000);
  CHECK(value(32000000, 0xFFFF) == -1000);
  CHECK(value(32200000, 0x8000) == -327680);
  CHECK(value(33000000, 1, 2) == 65538000);
  CHECK(value(34000000, 2, 1) == 65538000);
  CHECK(value(35000000, 0xFFFF, 0xFFFE) == -2000);
  CHECK(value(36000000, 0xFFFE, 0xFFFF) == -2000);
  CHECK(value(47000000, 0x4366, 0x8000) == 230500);     // 230.5
  CHECK(value(48000000, 0x8000, 0x4366) == 230500);
  CHECK(value(47700000, 0x3F80, 0) == 1000000);         // 1.0 times 1000
  CHECK(value(31800000, 214) == 2140000000);
  CHECK(tooBig(31800000, 215, 0));
  CHECK(tooBig(33000000, 0xFFFF, 0xFFFF));
  CHECK(!tooBig(33300000, 0x7FFF, 0xFFFF));             // 2147483.647, the largest
  CHECK(tooBig(47000000, 0x7FC0, 0) && tooBig(47000000, 0x7F80, 0) && tooBig(47000000, 0xFF80, 0));  // not a number, endless

  CHECK(knownBaud(9600) && knownBaud(115200) && !knownBaud(9601) && !knownBaud(0));
  std::printf(failures ? "%d checks failed\n" : "modbus.h: all checks passed\n", failures);
  return failures != 0;
}
