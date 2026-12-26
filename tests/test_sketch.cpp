// Runs the sketch itself against a pretend meter. Runs on a computer: tests/run.sh
#include <cstdio>
#include <functional>

#include "modbus_reader.ino"

using namespace sensorlink;
uint32_t fakeMs = 0;
uint8_t fakeLevel[8], fakeMode[8];
FakePower fakePower;
FakeSerial Serial1;
std::map<uint8_t, int32_t> fakeSettings;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

// ---------- The pretend meter ----------

static std::map<uint16_t, uint16_t> holding, input;
static int ignoreNext = 0;           // so many requests get no answer
static uint32_t answersAfterMs = 40;
static bool echoes = false, noisy = false, dead = false;
static int damageNext = 0;

void FakeSerial::write(const uint8_t* q, size_t n) {
  CHECK(open && fakeLevel[PIN_BUS_POWER] == LOW);
  sent.emplace_back(q, q + n);
  uint32_t at = fakeMs + 10;
  auto come = [&](uint8_t b) { coming.push_back({at, b}); };
  if (echoes) for (size_t i = 0; i < n; i++) come(q[i]);
  if (noisy) for (uint8_t b : {0x00, 0xFF, 0x01, 0x03}) come(b);
  CHECK(n == 8 && (q[1] == 3 || q[1] == 4) && modbus::crc16(q, 6) == (q[6] | q[7] << 8));
  if (dead || q[0] != 1) return;
  if (ignoreNext > 0) { ignoreNext--; return; }
  std::map<uint16_t, uint16_t>& table = q[1] == 3 ? holding : input;
  std::vector<uint8_t> a = {q[0], q[1], static_cast<uint8_t>(2 * q[5])};
  for (int i = 0; i < q[5]; i++) {
    const uint16_t address = static_cast<uint16_t>((q[2] << 8 | q[3]) + i);
    if (!table.count(address)) { a = {q[0], static_cast<uint8_t>(q[1] | 0x80), 2}; break; }
    a.push_back(table[address] >> 8);
    a.push_back(table[address] & 0xFF);
  }
  const uint16_t crc = modbus::crc16(a.data(), a.size());
  a.push_back(crc & 0xFF);
  a.push_back(crc >> 8);
  if (damageNext > 0) { damageNext--; a[3] ^= 0x10; }
  at = fakeMs + answersAfterMs;
  for (uint8_t b : a) { come(b); at += 1; }
}

struct Got {
  Report r;
  bool has(uint8_t code) const { return r.values.get(code, -999) != -999; }
  int32_t get(uint8_t code) const { return r.values.get(code, -999); }
};
static Got poll() {
  Got g;
  Serial1.sent.clear();
  measure(g.r, 25);
  // Between polls the module has no supply and nothing leaks into it
  CHECK(!Serial1.open && fakeLevel[PIN_BUS_POWER] == HIGH);
  CHECK(fakeMode[PIN_BUS_TX] == OUTPUT && fakeLevel[PIN_BUS_TX] == LOW && fakeMode[PIN_BUS_RX] == INPUT_PULLDOWN);
  return g;
}

int main() {
  setup();
  CHECK(fakeLevel[PIN_BUS_POWER] == HIGH && fakeMode[PIN_BUS_POWER] == OUTPUT);

  Got g = poll();  // fresh from the box: nothing chosen, nothing asked
  CHECK(Serial1.sent.empty() && !g.has(kRegister1) && g.get(kSensorFault) == 0 && g.get(kMainsOn) == 0);

  holding = {{0, 2301}, {100, 0xFFFF}, {101, 0xFFF6}};
  input = {{12, 0x4366}, {13, 0x8000}};
  fakeSettings = {{kRegisterChoice1, 31100000}, {kRegisterChoice2, 35000100}, {kRegisterChoice4, 47000012}};
  g = poll();
  CHECK(g.get(kRegister1) == 230100 && g.get(kRegister2) == -10000 && !g.has(kRegister3) && g.get(kRegister4) == 230500);
  CHECK(g.get(kSensorFault) == 0 && Serial1.sent.size() == 3 && Serial1.baud == 9600 && Serial1.format == SERIAL_8N1);

  echoes = noisy = true;
  g = poll();
  CHECK(g.get(kRegister1) == 230100 && g.get(kRegister4) == 230500 && g.get(kSensorFault) == 0);
  echoes = noisy = false;

  ignoreNext = 2;  // the third try works
  g = poll();
  CHECK(g.get(kRegister1) == 230100 && g.get(kSensorFault) == 0 && Serial1.sent.size() == 5);
  damageNext = 1;
  g = poll();
  CHECK(g.get(kRegister1) == 230100 && g.get(kSensorFault) == 0);

  fakeSettings[kRegisterChoice2] = 31000555;  // the meter has no such register
  g = poll();
  CHECK(g.get(kRegister1) == 230100 && !g.has(kRegister2) && g.get(kRegister4) == 230500 && g.get(kSensorFault) == 1);
  CHECK(Serial1.sent.size() == 3);  // it said no, so it isn't asked again
  fakeSettings[kRegisterChoice2] = 99;  // nonsense never reaches the bus
  g = poll();
  CHECK(Serial1.sent.size() == 2 && !g.has(kRegister2) && g.get(kSensorFault) == 1);
  fakeSettings[kRegisterChoice2] = 31000100;

  dead = true;
  const uint32_t before = fakeMs;
  g = poll();
  CHECK(!g.has(kRegister1) && !g.has(kRegister2) && !g.has(kRegister4) && g.get(kSensorFault) == 1);
  CHECK(Serial1.sent.size() == 5 && fakeMs - before < 15000);  // three tries for the first, then one each
  dead = false;

  // A meter that answers after 1.3 seconds: its answer to one question is never taken for the next one's
  answersAfterMs = 1300;
  g = poll();
  CHECK(!g.has(kRegister1) && !g.has(kRegister2) && g.get(kSensorFault) == 1);
  answersAfterMs = 900;
  g = poll();
  CHECK(g.get(kRegister1) == 230100 && g.get(kRegister2) == 65535000 && g.get(kSensorFault) == 0);
  answersAfterMs = 40;

  fakeSettings[kModbusParity] = 1;
  fakeSettings[kModbusBaud] = 19200;
  poll();
  CHECK(Serial1.format == SERIAL_8E1 && Serial1.baud == 19200);
  fakeSettings[kModbusParity] = 2;
  poll();
  CHECK(Serial1.format == 0x10);
  fakeSettings[kModbusBaud] = 9601;  // no such speed: a fault, and nothing on the bus
  g = poll();
  CHECK(Serial1.sent.empty() && !g.has(kRegister1) && g.get(kSensorFault) == 1);
  fakeSettings[kModbusBaud] = 9600;

  // Every wrap of millis() is harmless
  fakeMs = 0xFFFFFFFF - 350;
  g = poll();
  CHECK(g.get(kRegister1) == 230100);

  // The supply: told after a minute, and only once
  reported(true);
  CHECK(!reportNow());
  fakePower.USBREGSTATUS = 1;
  CHECK(!reportNow());
  delay(30000);
  CHECK(!reportNow());
  fakePower.USBREGSTATUS = 0;  // only a flicker
  CHECK(!reportNow());
  fakePower.USBREGSTATUS = 1;
  CHECK(!reportNow());
  delay(59000);
  CHECK(!reportNow());
  delay(1000);
  CHECK(reportNow());
  g = poll();
  CHECK(g.get(kMainsOn) == 1);
  reported(false);  // it got lost: told again a minute later
  CHECK(!reportNow());
  delay(60000);
  CHECK(reportNow());
  poll();
  reported(true);
  delay(60000);
  CHECK(!reportNow());

  std::printf(failures ? "%d checks failed\n" : "modbus_reader.ino with a pretend meter: all checks passed\n", failures);
  return failures != 0;
}
