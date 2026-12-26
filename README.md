# Modbus Reader

A small box that reads up to four numbers from a meter, solar inverter or motor drive over RS485 (Modbus RTU) and reports them by LoRa radio. You can print and build it yourself. It only reads: its program contains no code to write to a device.

| Closed | Battery pack tipped out to charge |
|---|---|
| ![The reader closed](docs/images/closed.png) | ![The reader's battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 83 × 113 × 24 mm. The words stand upright when it hangs with its two cables downward. The cables are not drawn.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

> [!CAUTION]
> - **Meters, inverters and drives have dangerous voltage next to their RS485 terminals.** An electrician does everything inside an electrical cabinet or behind a meter's cover, with the power off.
> - **Only with the owner's permission.** Never connect to the electricity board's meter, and never break a seal.
> - **One reader per bus.** If a PLC, data logger or energy system already asks the device over the same two wires, do not connect this one. Two askers disturb each other, and that can upset a running plant.
> - **No explosive areas.** Do not use it where fuel, gas, sewage gas, solvent vapor or dust can make an explosive mixture.

## Who it is for

Factories, commercial buildings, farms with drive-controlled pumps, solar plants, cold stores, water works, hotels, hospitals' utility rooms and schools: anywhere a machine or meter already knows the numbers, and nobody wants to pull a network cable to it.

**It must not be used for** machine protection, emergency stops, interlocks, billing, or in place of a certified alarm. Reports are minutes apart and can get lost.

## What it does

- **Reads up to four values,** such as voltage, power, energy and a fault code, every 15 minutes or at the time you set.
- **Fits most Modbus RTU devices** by settings, without a new program: address, speed, parity, and for each value the register, number type and scale.
- **Leaves out what it could not read.** It never repeats an old value. It sets `sensor_fault` instead.
- **Keeps the device's wiring apart from its own** with an isolated RS485 module, which stops ground currents between two places.
- **Runs from 10 to 36 V DC,** such as the 24 V supply that many cabinets have. When that goes away, its battery takes over and it says so.
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  D[Meter, inverter or drive] <-- RS485, read only --> M[Modbus reader]
  V[10-36 V DC supply] --> M
  B[Its own battery] --> M
  M -- LoRa --> R[Home receiver]
  M -- LoRaWAN --> G[Gateway and network server]
  R -- Wi-Fi --> S[Boodskap]
  G --> S
```

## How it fits together

![Cutaway of the reader on a wall, with one cable to a meter and one to a bought DC supply](docs/images/cutaway.png)

![Exploded view of the reader with every printed part and board named](docs/images/exploded.png)

The pictures are drawn from the 3D model and show the hand-wired boards. The meter and the supply stand for whatever you have. Small details on the bought boards are simplified, and the magnetic contacts, screws and most wires are not drawn.

## Parts and cost

About **₹4,700** for one reader, before delivery and without the DC supply. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The two dear parts are the isolated module and the converter. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Mornsun TD301D485H-A isolated RS485 module, 3.3 V, listed by DNA Technology. Ask for the price and stock before you plan with it | 658 |
| Recom R-78HB5.0-0.5L converter, 9 to 72 V in, 5 V out (DigiKey India, in stock). Mornsun's K78U05-500R3 should fit the same holes and costs less, but compare the datasheets | 1,423 |
| Fuse MF-MSMF020/60 (0.2 A, 60 V, resettable), SS110, SS14, SMBJ40A and SM712 diodes, AO3401A MOSFET | 120 (est.) |
| Capacitors: 22 µF 100 V, 100 nF 100 V, 2 × 10 µF, 2 × 100 nF. Resistors: 10 kΩ, 100 kΩ, 2.2 kΩ (¼ W), 120 Ω (¼ W) | 60 (est.) |
| Screw terminals: 3 poles of 3.5 mm, 2 poles of 5.08 mm. A 2-pin header with a jumper, perfboard | 60 (est.) |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which nobody has made or tested yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Screws: 4 pan head M2.5 × 10 (cable bars), 3 pan head M2.5 × 8 (pack's cover), 4 countersunk M2.5 × 8 (lid), 4 pan head wall screws 4 mm thick, with plugs | 45 (est.) |
| About 95 g of PETG or ASA filament | 105 (est.) |
| Shielded twisted pair cable with a third wire or shield, 5 to 6 mm thick, a two-core cable of the same thickness, wire, tape, epoxy | 200 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

**The DC supply** is a bought, certified 12 or 24 V one with a safe, isolated output (SELV or "Class 2"), or a cabinet's existing 24 V DC supply. The reader takes less than 1 W from it by our estimate.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board, the battery cell and your cables before you print. If yours differ, change `contact_l`, `contact_w` and `cable_d` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). A cable that is too thin for the bar needs a layer of heat-shrink tube.

Use PETG or ASA and 0.2 mm layers. Do not use PLA, because the charger gets warm and the latch bends often. The files already lie the right way up: the lid prints with its outside on the bed. Nothing needs supports.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl` | 1 | **6** | **50%** |
| `lid.stl` | 1 | 4 | 30% |
| `pack_shell.stl` | 1 | 4 | 30% |
| `pack_cover.stl` | 1 | 4 | 60% |
| `cable_bar.stl` | 2 | 4 | 100% |

[`modbus_reader_plate.3mf`](hardware/modbus_reader_plate.3mf) holds the parts together, and [`modbus_reader.step`](hardware/modbus_reader.step) is for changing them in a CAD program.

The case's settings matter. **In a computer simulation** at 40 °C, a case printed like this and held by all four wall screws carried these brief loads:

| Load | How many times over |
|---|---|
| 60 N (6 kg) pull on the RS485 cable | 4.6 |
| 60 N pull on the supply cable | 6.3 |
| 50 N tug at the cables, away from the wall | 2.1 |
| 20 N pull on the lid | 10 |

These are estimates and not physical tests. The tug away from the wall is the weak one, so clip the cables to the wall close to the case.

**Print the battery pack first and try its latch,** because its release was calculated and not tried.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf). The tables say the same.

**RS485 board,** on perfboard of 24 × 38 mm:

| Part | Between |
|---|---|
| AO3401A | S (source) to 3V3, D (drain) to the module's VCC |
| 10 kΩ | XIAO D0 and G (gate) |
| 100 kΩ, and 100 nF beside it | G and 3V3 |
| 10 µF and 100 nF | the module's VCC and GND |
| Module pins 1 VCC, 2 GND, 3 TXD, 4 RXD | D of the AO3401A, GND, D6, D7 |
| Module pins 8 B, 9 A, 10 RGND | terminals B, A, C. Leave pin 7 (VO) open |
| SM712 pins 1, 2, 3 | A, B, C |
| 120 Ω in series with the jumper | A and B |

**Supply board,** on perfboard of 26 × 26 mm:

| Part | Between |
|---|---|
| Fuse, then SS110 | supply + and the converter's IN, band toward the converter |
| SMBJ40A | converter's IN (band) and GND |
| 22 µF 100 V (+ to IN), 100 nF 100 V | converter's IN and GND |
| 10 µF | converter's OUT and GND |
| SS14 | converter's OUT and XIAO 5V, band toward the XIAO |
| 2.2 kΩ | XIAO 5V and GND |
| wire | supply − and GND |

**Battery pack:** + and − go to the BAT+ and BAT− pads under the XIAO. Solder that lead before the radio board covers them. The radio board uses D1 to D5 and D8 to D10, so leave those free.

**Keep the bus side apart.** Leave at least 4 mm between everything that touches A, B or C and everything else, also under the perfboard. Remove the copper pads in that gap. C must never touch the reader's GND.

> [!IMPORTANT]
> **Cut the XIAO's D0 pin before you join the two boards.** By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. The button would switch the RS485 module on.
>
> 1. D0 is the first pin on the left with the USB socket at the top. Cut it flush with its black strip, so that it can't enter the radio board. If the strip isn't soldered yet, pull that one pin out of it instead.
> 2. Join the boards. With no battery, no USB and nothing else on D0, measure between D0 and 3V3 on the XIAO. If the meter shows about 10 kΩ, the pin still touches.
> 3. Only then solder the D0 wire to the XIAO itself.

### Why it is wired like this

- The module takes about 35 mA even when nothing is said. The MOSFET gives it power for a second or so in each round.
- The fuse, the diodes and the converter's wide range cover swapped wires and ordinary spikes on a 24 V supply. That is by calculation and not tried.
- The SS14 keeps 5 V from a USB cable out of the converter. The 2.2 kΩ empties the 5 V line, so that a lost supply is noticed.
- **The isolation protects the electronics from ground currents. It does not make a mains voltage safe to touch.** The module's 2500 V is a one-minute test voltage and not an approval for protecting people.
- The module's pin order comes from public KiCad libraries, because its maker's page could not be opened from here. **Compare it with the datasheet before you solder or order.**

## Circuit board

The pictures of the board are [at the top of this page](#modbus-reader).

This board replaces both hand-wired boards. The radio boards are the same bought ones, and the program does not change. The hand wiring above is the other way to build the reader.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/modbus_reader_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| In [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `modbus_reader.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Changing the board in KiCad 9 |
| [`modbus_reader_gerbers.zip`](hardware/pcb/fabrication/modbus_reader_gerbers.zip) | The board maker. Order 2 layers, 1.6 mm, lead-free finish |
| [`modbus_reader_parts_list.csv`](hardware/pcb/fabrication/modbus_reader_parts_list.csv), [`modbus_reader_placement.csv`](hardware/pcb/fabrication/modbus_reader_placement.csv) | Having the small parts fitted. Choose the shop's part numbers yourself, and check each part's direction in the maker's preview |
| [`modbus_reader_schematic.pdf`](hardware/pcb/fabrication/modbus_reader_schematic.pdf), [`modbus_reader_assembly_drawing.pdf`](hardware/pcb/fabrication/modbus_reader_assembly_drawing.pdf) | Building and reviewing |

What is different from the hand wiring:

- **You don't cut the D0 pin.** The board doesn't join D0 to the radio board. Never plug the radio board straight onto the XIAO when you use this board.
- A second MOSFET protects the XIAO against a reversed lithium cell. Check the polarity with a meter all the same.
- A design rule in the KiCad project keeps copper of the bus side 4 mm away from all other copper.

| Plug | For |
|---|---|
| BATTERY, JST PH, 2 pins | The battery pack, from the spring contacts in the case |
| RS485, screw terminal B, A, C | The device. C is its common, GND or shield |
| SUPPLY, screw terminal +, − | 10 to 36 V DC |
| 120R END | Jumper. Close it only if the reader sits at the end of a long cable |

**Assembly:**

1. Solder the small parts, or have the board maker do it. Then solder the module, the converter, the terminals and the rest. Mind the capacitor's plus.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with these wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, 5V and GND, and SUPPLY + and − are not joined, and that none of A, B and C is joined to GND.
5. Give it power from USB first, without the lithium cell and with nothing on the terminals. Load the program. Take USB off.
6. Check the pack's polarity with a meter, and plug it in.
7. Cut all soldered pins under the board to 2 mm or less. Lay the board on the case's four posts and hold it with four **M2 × 5 mm** screws. Longer ones can come through the floor.

The computer found no part of the board in the way in the case. The heights of the radio board's socket (8.5 mm) and pins are our estimates, and leave little room under the lid, so measure a kit before you order boards.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

> [!WARNING]
> Take the supply **and** the RS485 cable off before you connect the XIAO to a computer. The reader's GND is the supply's minus, so USB would join the plant's wiring to your computer.

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/modbus_reader`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The green light blinks once when the radio works. Five red blinks mean a fault.

## Putting it together

![Inside of the case: RS485 board on the left, radio and supply board on the right, a clamp for each cable at the far wall](docs/images/inside.png)

Finish all the soldering before the LiPo cell goes in.

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. With the circuit board, follow [its assembly steps](#circuit-board). By hand: cut the D0 pin and check it as described under [Wiring](#wiring), solder everything as in the diagram, and insulate every joint. Stick the boards down with foam tape about 3 mm thick that does not conduct. The USB socket faces the cables. Keep the antenna flat along a side wall, away from the supply board.
3. Leave the four wall screw holes free: two are beside the boards, and two are under the pack.
4. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, do not solder onto the cell itself, and if its plug has to go, change **one wire at a time**.
5. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.

## Testing it on the table

You need a USB to RS485 adapter and a Modbus slave simulator on a computer. Set the simulator to address 1, 9600 baud, no parity, and holding register 0 to 2301.

| Do this | It should |
|---|---|
| Snap the pack in, with `register_1` set to `31100000` | report `register_1` = 230.1 at the next report |
| Pull the RS485 plug | report `sensor_fault` and no `register_1` |
| Connect 12 V DC with the current limit at 0.2 A | report `mains_on` within about two minutes |
| Swap the supply's wires, for a moment | take no current. Swap them back |
| Take the supply away | go on from its battery, and report `mains_on` = 0 |

## Fitting it

**Choose the place first.** A dry indoor wall below 40 °C and out of the sun, because of the lithium cell. Not inside a metal cabinet, because no radio gets out. Not next to a drive's motor cable, which disturbs RS485.

**Before an electrician connects it, check in the device's manual:**

- It speaks **Modbus RTU over RS485**. RS232, Modbus TCP and makers' own protocols do not work.
- Its RS485 port is **separated from the mains**. Words such as "isolated" or "SELV" say so. **If the manual doesn't say, or the device is a very cheap one, do not connect it:** some have a port that carries mains voltage.
- Nothing else asks on that port, as in the warning at the top.

Then:

1. Set the registers, address, speed and parity, and see one good test on the table.
2. Screw the case to the wall with **all four** screws, cables downward.
3. Lay the RS485 cable apart from mains cables. Bring both cables in through their holes, lay them in the grooves, and screw a cable bar down on each until it can't be pulled through.
4. The electrician switches the device and the cabinet off, checks that they are dead, and connects A to A, B to B, and C to the device's common. Without a common terminal, leave C open, or ask the device's maker. **Some makers swap the names A and B.** If there is no answer, swap the two wires. That does no harm.
5. Connect the DC supply last: plus to +, minus to −. Put on the lid, and snap in the pack.

Compare the four values with the device's own display before you trust them.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The reader has its own card there.
2. Give it a name, and fill in the settings from the device's manual.

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 900 | Time between reports |
| `modbus_address` | 1 | The device's address, 1 to 247 |
| `modbus_baud` | 9600 | 1200, 2400, 4800, 9600, 14400, 19200, 28800, 38400, 57600, 76800 or 115200 |
| `modbus_parity` | 0 | 0 none, 1 even, 2 none with two stop bits. Odd parity is not possible on this chip |
| `register_1` to `register_4` | 0 | What to read, as below. 0 is nothing |

### Choosing a register

One number says everything, **F T S AAAAA**:

| Digit | Meaning |
|---|---|
| F | 3 holding register, 4 input register |
| T | 1 unsigned 16 bit, 2 signed 16 bit, 3 or 4 unsigned 32 bit, 5 or 6 signed 32 bit, 7 or 8 floating point 32 bit. For 32 bit, the odd digit is for the high word first and the even one for the low word first |
| S | 0 as it is, 1 ÷10, 2 ÷100, 3 ÷1000, 4 ÷10000, 5 ×10, 6 ×100, 7 ×1000, 8 ×10000 |
| AAAAA | The address that goes over the wire, 00000 to 65535 |

Manuals often count from 1 and put the kind in front: "40001" is holding register address **0**, "30013" is input register address **12**.

| The manual says | Setting |
|---|---|
| Holding register 40001, unsigned, in tenths of a volt | `31100000` |
| Holding register 40101, signed 32 bit, high word first | `35000100` |
| Input register 30013, floating point, high word first | `47000012` |

If a 32 bit value makes no sense, try the other word order.

### What it reports

| Name | Meaning |
|---|---|
| `register_1` to `register_4` | the values, with three decimals |
| `sensor_fault` | a chosen value did not arrive, does not fit, or its setting makes no sense |
| `mains_on` | the DC supply is there. A change is told after a minute |
| `battery_mv`, `battery_low` | the reader's own battery |

Values above 2,147,483 do not fit into a report. Scale them down, for example Wh to kWh with S = 3. The name `mains_on` is shared with other sensors. Here it means the DC supply, and not that the mains is safe or dead.

You can also change the settings by USB **with the supply and the RS485 cable off**: open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"register_1": 47000012}`. `{"link": "receiver"}` goes back to the home receiver.

## Its battery

**About ten months without a supply, with a report every 15 minutes.** This is a calculation and not a measurement: about 5 mAh a day from about 1500 usable mAh. If the device does not answer, the reader tries longer, and the time falls to three or four months.

With the supply connected, the XIAO keeps a full pack full. It charges with only about 50 mA and gives up after 10 hours, so it cannot fill an empty one. To start, and after a long time without a supply, charge the pack by itself:

1. Press the button at the pack's end toward the pack, and lift that end out.
2. Take the pack out and plug in a standard USB-C cable and charger. It takes two to three hours. The case has no USB opening, so that the pack is never charged in place.
3. Tabs in first, then press the other end down until it clicks.

With the supply on, the reader keeps working while the pack is out. That is not tried.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented or unprotected cell. A cell that is kept full for years in a warm room can swell, so look at it once a year.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **A right answer can still be the wrong number.** The reader can't know if you chose the wrong register, type or scale. Compare with the display.
- **The four values are read one after another,** a fraction of a second apart, so they do not belong to exactly the same moment.
- **Devices that take more than a second to answer** count as silent.
- **A long outdoor cable** needs proper lightning protection. The surge diodes here are for static and small spikes only.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them. Modbus itself has no protection: anybody at the cable can read and write.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the modbus reader and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 230 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This is a proof of concept. A company that takes it further should at least do this:

**Test what is only calculated**
- Read real meters, inverters and drives from several makers, at every speed and parity, over 1 m and 500 m of cable, next to a running drive.
- Measure how soon the RS485 module is ready after it gets power. 300 ms is our guess.
- Try 9 to 40 V, swapped wires, surges, and thousands of supply cuts. Measure the converter's heat in the closed case.
- Measure the current from the battery, the radio's range beside cabinets, and pull on the cables with a scale after weeks at 40 °C.

**Improve**
- Use a digital isolator and an RS485 chip with safety-approved reinforced insulation, tested as a whole, in a housing for a DIN rail with an outside antenna.
- Add odd parity, blocks of registers, 64 bit values, more than one device, and a list of ready settings for common meters.
- Use a certified radio module on one board, a charger that watches the cell's temperature, and signed updates by radio.
- Add a small display or light for "device answers" at the place of installation.

**Ask a test lab about**
- Electrical safety, such as IEC 61010-1 or IEC 62368-1, with the insulation needed next to mains equipment, and electromagnetic compatibility for industry (IEC 61000-6-2 and -6-4).
- The lithium cell: IEC 62133-2, with BIS registration in India, and UN 38.3 for transport.
- Equipment type approval of the radio by India's WPC, and the rules of every other country of sale.

This list comes from general knowledge of such products. It is a start for that talk, and not a statement of which rules apply.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/modbus_reader`](firmware/modbus_reader) | The program. `modbus_reader.ino` and `modbus.h` are about Modbus. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
