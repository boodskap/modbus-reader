// Modbus reader: asks a meter, inverter or drive for up to four numbers over isolated RS485 and
// reports them by LoRa. It only reads (functions 3 and 4) and has no code to write to a device.
//
// Which registers, and the bus settings, are settings: see config.h and the README.
// Runs from 10-36 V DC. Its battery takes over when that goes away, and tells so.
#include "sensor_node.h"

#include "modbus.h"

// ---------- Pins ----------

constexpr uint8_t PIN_BUS_POWER = D0;  // switches the RS485 module's 3.3 V
constexpr uint8_t PIN_BUS_TX = D6;     // to TXD of the module
constexpr uint8_t PIN_BUS_RX = D7;     // from RXD of the module

// ---------- The bus ----------

bool openBus() {
  const int32_t baud = setting(sensorlink::kModbusBaud);
  if (!modbus::knownBaud(baud)) return false;
  digitalWrite(PIN_BUS_POWER, BUS_POWER_ON);
  uint16_t format = SERIAL_8N1;
  if (setting(sensorlink::kModbusParity) == 1) format = SERIAL_8E1;
  if (setting(sensorlink::kModbusParity) == 2) format |= UARTE_CONFIG_STOP_Two << UARTE_CONFIG_STOP_Pos;
  Serial1.begin(baud, format);
  delay(BUS_START_MS);
  return true;
}

void closeBus() {
  // The supply first: a low TX pin would put a signal on the bus while the module still runs
  digitalWrite(PIN_BUS_POWER, !BUS_POWER_ON);
  delay(5);
  Serial1.end();
  // Both pins low, so that no current creeps into the module while it is off
  pinMode(PIN_BUS_TX, OUTPUT);
  digitalWrite(PIN_BUS_TX, LOW);
  pinMode(PIN_BUS_RX, INPUT_PULLDOWN);
}

modbus::Answer ask(const modbus::Choice& choice, uint16_t (&words)[2]) {
  const uint8_t device = setting(sensorlink::kModbusAddress);
  uint8_t request[modbus::REQUEST_BYTES];
  if (!modbus::buildRequest(device, choice, request)) return modbus::Answer::kNotYet;
  delay(BUS_QUIET_MS);
  while (Serial1.available()) Serial1.read();
  Serial1.write(request, sizeof request);

  uint8_t got[64];
  size_t length = 0;
  // Eight bytes to send and up to nine to come take 0.16 s at 1200 baud
  const uint32_t patience = ANSWER_TIMEOUT_MS + 200000UL / setting(sensorlink::kModbusBaud);
  const uint32_t start = millis();
  while (millis() - start < patience) {
    bool more = false;
    while (Serial1.available()) {
      if (length == sizeof got) {  // only noise so far: keep the newer half
        memmove(got, got + sizeof got / 2, sizeof got / 2);
        length = sizeof got / 2;
      }
      got[length++] = Serial1.read();
      more = true;
    }
    if (more) {
      const modbus::Answer answer = modbus::findAnswer(got, length, device, choice, words);
      if (answer != modbus::Answer::kNotYet) return answer;
    }
    delay(2);
  }
  // An answer that is only late must not be taken for the answer to the next question
  delay(LATE_ANSWER_MS);
  return modbus::Answer::kNotYet;
}

// ---------- The supply ----------

bool supplyIsOn() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

bool measuredOn = false, toldOn = false, everTold = false;
bool changing = false;
uint32_t changedAt = 0;

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  digitalWrite(PIN_BUS_POWER, !BUS_POWER_ON);
  pinMode(PIN_BUS_POWER, OUTPUT);
  pinMode(PIN_BUS_TX, OUTPUT);
  digitalWrite(PIN_BUS_TX, LOW);
  pinMode(PIN_BUS_RX, INPUT_PULLDOWN);
}

// Asked every two seconds while the reader sleeps. Only the supply is told early: the meter is asked
// once in each period.
bool reportNow() {
  if (!everTold || supplyIsOn() == toldOn) {
    changing = false;
    return false;
  }
  if (!changing) {
    changing = true;
    changedAt = millis();
  }
  return millis() - changedAt >= SUPPLY_STEADY_MS;
}

void measure(sensorlink::Report& report, float) {
  static const uint8_t CHOICES[] = {sensorlink::kRegisterChoice1, sensorlink::kRegisterChoice2,
                                    sensorlink::kRegisterChoice3, sensorlink::kRegisterChoice4};
  static const uint8_t VALUES[] = {sensorlink::kRegister1, sensorlink::kRegister2,
                                   sensorlink::kRegister3, sensorlink::kRegister4};
  bool fault = false;
  bool wanted = false;
  for (const uint8_t code : CHOICES) wanted |= setting(code) != 0;

  if (wanted && openBus()) {
    bool silent = false;  // a register got no answer at all, so the others get one try each
    for (uint8_t i = 0; i < 4; i++) {
      if (setting(CHOICES[i]) == 0) continue;
      modbus::Choice choice;
      modbus::Answer answer = modbus::Answer::kNotYet;
      uint16_t words[2] = {0, 0};
      int32_t value;
      if (modbus::parseChoice(setting(CHOICES[i]), choice)) {
        for (uint8_t t = 0; t < (silent ? 1 : TRIES) && answer == modbus::Answer::kNotYet; t++) {
          stillRunning();
          answer = ask(choice, words);
        }
        silent = answer == modbus::Answer::kNotYet;
      }
      if (answer == modbus::Answer::kWhole && modbus::toThousandths(choice, words, value)) {
        report.values.add(VALUES[i], value);
      } else {
        fault = true;  // a value that is missing is left out, never repeated from before
      }
    }
    closeBus();
  } else if (wanted) {
    fault = true;  // a speed that the chip can't make
  }

  report.values.add(sensorlink::kSensorFault, fault);
  measuredOn = supplyIsOn();
  report.values.add(sensorlink::kMainsOn, measuredOn);
}

void reported(bool delivered) {
  changing = false;  // after a report that got lost, wait a minute again
  if (!delivered) return;
  toldOn = measuredOn;
  everTold = true;
}

void setup() { beginNode(); }
void loop() { runNode(); }
