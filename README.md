# Prototyping Slice, Terminal Connectors (PRTO_CONN)

PRTO_CONN is a prototyping slice for building a new slice's circuit by
hand before it gets a board of its own. It carries the slice core (bus
socket, Nano, 12 V to 5 V buck, status LED and E-stop input) and brings
the Nano's free pins out to screw terminals, each paired with GND, with
2×10 headers of +12V, +5V and +3.3V against GND for supply.

**Board:** S, 70 × 100 mm · **MCU:** Arduino Nano ·
**Generation:** G3 · details in [`slice.yaml`](slice.yaml)

**Site:** [schematic, board renders, fab outputs and case](https://feastorg.github.io/hardware/Slice_PRTO_CONN_S2L/)

## Connections

Sixteen 2-position TE 282834-2 screw terminals (2.54 mm), each with the
signal on pin 1 and GND on pin 2; the silkscreen names both. Along the
top edge, left to right:

| Ref | Label on the board | What it carries |
| --- | --- | --- |
| J9 | GND / D6 | pin 1 D6, pin 2 GND |
| J8 | GND / D7 | pin 1 D7, pin 2 GND |
| J7 | GND / D8 | pin 1 D8, pin 2 GND |
| J6 | GND / D9 | pin 1 D9, pin 2 GND |
| J5 | GND / D10 | pin 1 D10, pin 2 GND |
| J4 | GND / D11 | pin 1 D11, pin 2 GND |
| J3 | GND / D12 | pin 1 D12, pin 2 GND |

Along the right-hand edge, top to bottom:

| Ref | Label on the board | What it carries |
| --- | --- | --- |
| J2 | GND / D13 | pin 1 D13, pin 2 GND |
| J17 | GND / RESET | pin 1 the Nano's RESET, pin 2 GND |
| J16 | GND / A7 | pin 1 A7, pin 2 GND |
| J15 | GND / A6 | pin 1 A6, pin 2 GND |
| J14 | GND / A3 | pin 1 A3, pin 2 GND |
| J13 | GND / A2 | pin 1 A2, pin 2 GND |
| J12 | GND / A1 | pin 1 A1, pin 2 GND |
| J11 | GND / A0 | pin 1 A0, pin 2 GND |
| J10 | GND / AREF | pin 1 the Nano's AREF, pin 2 GND |

Supply headers, 2×10 at 2.54 mm, near the top left; odd pins carry the
rail and even pins GND:

| Ref | Label on the board | What it carries |
| --- | --- | --- |
| J18 | +12V GND | bus +12V on odd pins, GND on even pins |
| J20 | +3V3 GND | +3.3V (the Nano's 3V3 pin) on odd pins, GND on even pins |
| J19 | +5V GND | +5V from the buck on odd pins, GND on even pins |

Draw up to 2 A from J18: its +12V track rises about 7 °C at that current
(IPC-2221, 1 oz). The +5V on J19 comes from the 2 A buck that also runs the
Nano. The +3V3 on J20 is the Nano's 3V3 pin: 50 mA at most, from its FT232RL
(Arduino A000005 datasheet, power tree).

## Nano pin map

| Pin | Net | Purpose |
| --- | --- | --- |
| D2 | E_STOP_IN | E-stop input, LOW = stop: bus E_STOP through R1 (1k), 100k pull-down R2 |
| D3 | INT | bus INT |
| D4 | SYNC | bus SYNC |
| D5 | LED | WS2812B status LED |
| D6-D13 | D6-D13 | terminals J9-J2 |
| A0-A3, A6, A7 | A0-A3, A6, A7 | terminals J11-J16 |
| AREF, RESET | AREF, RESET | terminals J10, J17 |
| A4 / A5 | I2C_DAT / I2C_CLK | bus I2C |

## Status

- Built: not yet built. The silkscreen title reads
  `BREAD Slice / Prototyping / Terminal Connectors / SLC_PRTO_CONN / G3 r1 12-2026`.
- Hand parts: A1 (Arduino A000005), D1, J1 (Sullins PPTC101LGBN-RC), J2-J17
  (TE 282834-2), J18-J20 (Sullins PRPC010DAAN-RC), R1 and R2. R1 and R2 are
  on the front; soldering them by hand keeps JLC's parts on the back only.
- Assembly: snap the JLC panel's rails off and sand the edge before soldering
  the hand parts; a break-off tab sits partly in front of D1. The two on the top
  edge sit in front of J4, J5, J7 and J8.
- Tested: no bench records yet.
- Known issues:
  [#6](https://github.com/feastorg/Slice_PRTO_CONN_S2L/issues/6) (the
  template parts this board lacks: reverse diode, 47u bulk capacitor and the
  Nano's 100n).

## Use

**Do not plug USB into a Slice that sits in an unpowered Loaf.** USB feeds the
Nano's +5V. From there current runs back through the buck (L1, then U1's
internal switch) onto the +12V bus, at about 4 V by calculation. Every Slice in
the Loaf shares that bus, so one laptop port may try to power them all. Power
the Loaf first, or take the Slice out.

Firmware: none; the board is a base for whatever circuit is built on it.
A sketch for it must read the e-stop (D2 on a Nano) with no internal
pull-up, as
[Slice firmware](https://github.com/feastorg/bread-infra/blob/main/spec/slice/firmware.md#e-stop-input)
requires of a G3 board.
