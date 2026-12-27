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
| J18 | 12V 1.2A, +12V GND | bus +12V through the resettable fuse F1 on odd pins, GND on even pins |
| J20 | 3V3 50mA, +3V3 GND | +3.3V (the Nano's 3V3 pin) on odd pins, GND on even pins |
| J19 | +5V GND | +5V from the buck on odd pins, GND on even pins |

**J18 carries 12 V and stands beside J20, the Nano's 3.3 V.** Check the label before you plug in: 12 V on J20
can destroy the Nano.

**Draw 1.2 A at most from J18.** F1 (PTTC SMD1812P200TF/16) holds 2 A at 23 °C and 1.45 A at 70 °C, and trips at
3.5 A.

A short here takes the 12 V of the whole stack down until F1 trips, which takes seconds, and with a small
supply it may never trip. The other Slices then start again by themselves. Press the stop and switch the
Loaf off before you clear the short.

**Never mains.** The screw terminals go straight to the Nano's pins, which take 0 to 5 V.

The +5V on J19 comes from the 2 A buck that also runs the Nano. The +3V3 on
J20 is the Nano's 3V3 pin: 50 mA at most, from its FT232RL (Arduino A000005
datasheet, power tree).

## Nano pin map

| Pin | Net | Purpose |
| --- | --- | --- |
| D2 | E_STOP_IN | E-stop input, LOW = stop, through the buffer U2 |
| D3 | INT | bus INT, through JP3 |
| D4 | SYNC | bus SYNC, through JP4 |
| D5 | LED | WS2812B status LED |
| D6-D13 | D6-D13 | terminals J9-J2 |
| A0-A3, A6, A7 | A0-A3, A6, A7 | terminals J11-J16 |
| AREF, RESET | AREF, RESET | terminals J10, J17 |
| A4 / A5 | I2C_DAT / I2C_CLK | bus I2C, through JP2 / JP1 |

**D2 is the stack's e-stop. Never make it an output and never switch its pull-up on. Do not run
example sketches that use pins 2 to 5:** D3, D4 and D5 are INT, SYNC and the status LED.
U2 keeps such a sketch from holding the other Slices at run, but this Slice would no longer see a stop.

JP1–JP4, named on the silkscreen above "JP: BUS", are solder jumpers, bridged
as made. Cut one to free its Nano pin from the bus.

## Status

- Built: not yet built. The silkscreen title reads
  `BREAD Slice / Prototyping / Terminal Connectors / SLC_PRTO_CONN / G3 r1 12-2026`.
- Hand parts: A1 (Arduino A000005) in two 1x15 2.54 mm female headers (Sullins PPTC151LFBN-RC or
  equal), D1, J1 (Sullins PPTC101LGBN-RC), J2-J17 (TE 282834-2) and J18-J20 (Sullins
  PRPC010DAAN-RC). JLC places the other 16 parts, all on the back.
- Assembly: snap the JLC panel's rails off and sand the edge before soldering
  the hand parts; a break-off tab sits partly in front of D1. The two on the top
  edge sit in front of J4, J5, J7 and J8.
- Tested: no bench records yet.
- Known issues:
  [#6](https://github.com/feastorg/Slice_PRTO_CONN_S2L/issues/6) (the
  template's 47u bulk capacitor and the Nano's 100n, which this board lacks). D3 now
  keeps a reversed supply off the buck.

## Use

**Fit the Loaf's printed guide, supply off, and check that pin 1 meets pin 1.** One pin off puts 12 V
on the bus lines.

**USB does not feed the Loaf.** On USB alone, everything on this Slice's +5V runs from the PC's
port. The Nano's own fuse is 500 mA. D3 keeps USB off the +12V bus, apart from its leakage
(B340A: 0.5 mA at most at 25 °C, 20 mA at 100 °C), and the buck stays off until the bus has 7 to 8 V.

Firmware: only a bench test sketch, a PlatformIO project in `firmware/`. Once a
second it prints the e-stop input on serial and shows it on the status LED, for the
steps of [`docs/testing.md`](docs/testing.md). It has not run on hardware.
The board is a base for whatever circuit is built on it. The sketch for that must
read the e-stop (D2 on a Nano) with no internal pull-up, as
[Slice firmware](https://github.com/feastorg/bread-infra/blob/main/spec/slice/firmware.md#e-stop-input)
requires of a G3 board.
