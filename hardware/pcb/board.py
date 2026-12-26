"""Modbus reader board. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("modbus_reader", "Modbus reader board",
          # The corner is left out for the battery pack's wires. The wall screws lie beyond x = -30 and 30
          outline=[(-29.6, 44.4), (-25.2, 44.4), (-25.2, 41.7, .5), (29.6, 41.7), (29.6, 93.0), (-29.6, 93.0)],
          radius=0.6, date="2026-12-26",
          holes=[(26.5, 43.9, 2.2), (-21.0, 43.9, 2.2), (6.6, 90.0, 2.2), (-26.8, 90.0, 2.2)],
          texts=[("B", -20.6, 83.4), ("A", -17.1, 83.4), ("C", -13.6, 83.4), ("+", 26.4, 81.6), ("-", 21.3, 81.6)],
          isolated=("BUS_A", "BUS_B", "BUS_C", "BUS_TERM", "unconnected-(U3*"), gap=4.0, fed=("DCP_PWR", "RS_PWR"),
          notes=["Pins as in modbus_reader.ino: D0 RS485 supply (LOW = on), D6 transmit, D7 receive.",
                 "SUPPLY takes 10 to 36 V DC from a certified low voltage supply. Its minus is this board's GND.",
                 "The RS485 side (BUS_A, BUS_B, BUS_C) is isolated from GND inside U3 and stays 4 mm away on the board.",
                 "The isolation keeps ground currents out. It is not made to protect people from mains voltage."])
b.core(xiao=(1.4, 57.0), wio=(20.0, 57.0), rot=0, d0="RS485_ON", d6="TXD", d7="RXD")
b.battery(plug=(-26.4, 50.4), fet=(16.5, 64.2), res=(21.3, 64.2))
b.radio_caps(c10u=(16.5, 60.4), c100n=(21.3, 60.4))
SMA, SMB = "Diode_SMD:D_SMA", "Diode_SMD:D_SMB"
B = "Supply, 10 to 36 V DC"
T = "TerminalBlock_Phoenix:TerminalBlock_Phoenix_"
b.add("J2", "Connector_Generic:Conn_01x02", T + "MKDS-1,5-2-5.08_1x02_P5.08mm_Horizontal", "SUPPLY 10-36V", {1: "DCIN_PWR", 2: "GND"}, (26.4, 87.6), 180, "MKDS 1,5/ 2-5,08", "Screw terminal, 2 poles, 5.08 mm", B)
b.add("F1", "Device:Polyfuse", "Fuse:Fuse_1812_4532Metric", "0.2A 60V", {1: "DCIN_PWR", 2: "DCF_PWR"}, (1.6, 83.6), 0, "MF-MSMF020/60", "Resettable fuse 0.2 A hold, 60 V, 1812", B)
b.add("D2", "Device:D_Schottky", SMA, "SS110", {1: "DCP_PWR", 2: "DCF_PWR"}, (-4.4, 83.2), 90, "SS110", "Schottky diode 100 V 1 A, SMA, against swapped wires", B)
b.add("D3", "Device:D_Zener", SMB, "SMBJ40A", {1: "DCP_PWR", 2: "GND"}, (1.9, 79.0), 0, "SMBJ40A", "Surge diode 40 V, one direction, SMB", B)
b.add("C3", "Device:C_Polarized", "Capacitor_THT:CP_Radial_D8.0mm_P3.50mm", "22uF 100V", {1: "DCP_PWR", 2: "GND"}, (12.2, 85.2), 0, "22 uF 100 V, 8 mm, at most 12 mm high", "Electrolytic capacitor 22 uF 100 V", B)
b.cap("C4", "100nF", {1: "DCP_PWR", 2: "GND"}, (7.6, 82.4), 90, "0805", "X7R 100 V", B)
b.add("U4", "Converter_DCDC:R-78HB5.0-0.5", "Converter_DCDC:Converter_DCDC_RECOM_R-78HB-0.5L_THT", "R-78HB5.0-0.5L", {1: "DCP_PWR", 2: "GND", 3: "V5_PWR"}, (10.2, 77.1), 270, "R-78HB5.0-0.5L", "Converter to 5 V, 9 to 72 V in, bent pins", B)
b.cap("C5", "10uF", {1: "V5_PWR", 2: "GND"}, (6.0, 74.6), 90, "0805", "X5R 16 V", B)
b.add("D4", "Device:D_Schottky", SMA, "SS14", {1: "+5V", 2: "V5_PWR"}, (0.6, 74.4), 0, "SS14", "Schottky diode 40 V 1 A, SMA, so that USB can't feed the converter", B)
b.res("R4", "2.2k", {1: "+5V", 2: "GND"}, (-5.6, 74.6), 90, "1206", block=B)
B = "Isolated RS485"
b.add("Q2", "Transistor_FET:AO3401A", "Package_TO_SOT_SMD:SOT-23", "AO3401A", {1: "RS_GATE", 2: "+3V3", 3: "RS_PWR"}, (-17.4, 47.9), 0, "AO3401A", "P-channel MOSFET, SOT-23, switches the RS485 module", B)
b.res("R2", "10k", {1: "RS485_ON", 2: "RS_GATE"}, (-12.6, 44.4), 0, block=B)
b.res("R3", "100k", {1: "+3V3", 2: "RS_GATE"}, (-12.6, 47.0), 0, block=B)
b.cap("C6", "100nF", {1: "+3V3", 2: "RS_GATE"}, (-12.6, 49.6), 0, block=B)
b.cap("C7", "10uF", {1: "RS_PWR", 2: "GND"}, (-17.6, 52.4), 0, "0805", "X5R 10 V", B)
b.cap("C8", "100nF", {1: "RS_PWR", 2: "GND"}, (-12.6, 52.4), 0, block=B)
b.add("U3", "boodskap:TD301D485H-A", "boodskap:TD301D485H-A", "TD301D485H-A", {1: "RS_PWR", 2: "GND", 3: "TXD", 4: "RXD", 7: None, 8: "BUS_B", 9: "BUS_A", 10: "BUS_C"}, (-19.6, 64.6), 0, "TD301D485H-A", "Isolated RS485 module, changes direction by itself", B)
b.add("D5", "Diode:SM712_SOT23", "Package_TO_SOT_SMD:SOT-23", "SM712", {1: "BUS_A", 2: "BUS_B", 3: "BUS_C"}, (-17.2, 79.0), 90, "SM712", "Surge diodes for RS485, SOT-23", B)
b.res("R5", "120", {1: "BUS_A", 2: "BUS_TERM"}, (-22.4, 78.6), 90, "1206", block=B)
b.add("JP1", "Connector_Generic:Conn_01x02", "Connector_PinHeader_2.54mm:PinHeader_1x02_P2.54mm_Vertical", "120R END", {1: "BUS_TERM", 2: "BUS_B"}, (-26.9, 81.6), 0, "Pin header 1x2, 2.54 mm, with a jumper", "Jumper: closed only at the end of a long cable", B)
b.add("J3", "Connector_Generic:Conn_01x03", T + "PT-1,5-3-3.5-H_1x03_P3.50mm_Horizontal", "RS485", {1: "BUS_C", 2: "BUS_A", 3: "BUS_B"}, (-13.6, 87.6), 180, "PT 1,5/ 3-3,5-H", "Screw terminal, 3 poles, 3.5 mm", B)
run(b)
