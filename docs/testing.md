---
title: "Testing Instructions"
description: "First power-up of the terminal connector prototyping slice."
---

# Testing

The board is not built, so nothing has been measured. Values marked "calculated" are mine. This page tests
the core that comes with the board: the supply, the e-stop input and the LED. What you build on it needs
its own test, and the last section says how to start that. If a step fails, switch off, do what it says,
and repeat it before you go on.

- **You need** a bench supply that goes from 6 to 12 V, 2 A, with a current limit and an output switch; a
  meter; an oscilloscope; a 1x10 strip of pins for J1; two of 1 kΩ, one with a switch on two clip leads,
  the **stop lead**; one of 10 Ω, 50 W, on a metal plate; a thermometer; and a Loaf with an [e-stop
  chain](https://github.com/feastorg/Loaf_x004/blob/main/docs/controller-wiring/index.md#e-stop) for the
  last test.
- **The test sketch** is in `firmware/`. Load it with the Nano on the desk, from the repo's root:
  `pio run -d firmware -t upload`, then `pio device monitor -d firmware`, 115200 baud. It takes no
  commands. Once a second it prints `D2:0` or `D2:1`: the Nano's D2, where 0 is stop. On the desk D2 is
  open, so either is right there. On the board the LED, D1, is blue for a second after a reset, then red
  while D2 is 0 and green while it is 1. **With the stop line open `D2:0` and red are right.** It sets no
  other pin. Opening the monitor usually resets the Nano. It has not run on a board.
- **What can hurt:** little here, but a short on 12 V burns you. Take rings and watches off. **With the
  Nano fitted, never hold a loose probe on J1 pin 2:** pin 3 beside it is SCL, and 12 V there destroys the
  Nano. The 10 Ω gets too hot to touch in step 11.
- **"Switch off"** means: USB out, the 12 V off at the supply's output switch, then wait 5 s. **If
  something smokes or gets hot: the 12 V first, then USB.**
- **Where things are.** On J1 pin 1 is the square pad, and the labels count from it: GND, 12V, SCL, SDA,
  GND, ESTOP, INT, SYNC, 12V, GND. The Nano's holes count from the end away from "USB". On J1's side: 4
  GND, 5 D2, 8 D5, 9 to 15 D6 to D12. On the far side: 2 GND, 4 5V, 5 A7, 6 A6, 9 to 12 A3 to A0, 14 3V3,
  15 D13.

## Before power

1. **Look.** Lay the board on something that does not conduct, with the Nano out. On the back: D3's band
   points toward C1 and U1, and there are no bridges at U1 and U2. On the front: D1 shines out over the
   edge beside "LED". No solder bridges between the pins of J1: pin 2 (12V) is beside pin 3, the bus clock.
2. **Measure,** meter on ohms, the Nano out.

   | Red lead | Black lead | Good | If not |
   | --- | --- | --- | --- |
   | J1 pin 2 (12V) | J1 pin 1 (GND) | climbs above 10 kΩ | near 0: a bridge, or a short near D3 or C1 |
   | Nano hole 5V | GND | climbs above 1 kΩ | near 0: a short near U1, L1, C3 or D1 |
   | U1 pin 1 (back, at `*`), on the pin itself | Nano hole 5V | under 1 Ω | open: solder it. Without it +5V follows the 12 V and destroys D1 and U2 |
   | J1 pin 6 (ESTOP) | GND | about 101 kΩ | R1 or R2 is not soldered |
   | J1 pin 2 (12V) | the +12V pins of J18 | under 1 Ω | F1 is open |

3. **The terminals.** Nano out. From pin 1 of each terminal, the way away from GND on its label, to the
   Nano hole of the same name: under 1 Ω. Pin 2 of all sixteen, J2 to J17, to GND: under 1 Ω. Each pin 1 to
   GND: open. RESET is hole 3 and AREF hole 13 on the far side. A wrong one: look for a dry joint or a
   bridge at that terminal.

## First power

Supply minus to J1 pin 1 (GND), plus to J1 pin 2 (12V), **limit 0.1 A**. Check the polarity at the wire
ends with the meter first. D3 keeps a reversed supply off the 5 V side, but not off J18: what is connected
there gets it reversed. 12 V on pin 3 destroys the Nano's and other parts' bus pins. Use the output switch,
not a live plug.

4. Nano out. Set 6 V and switch on: +5V, at the Nano's 5V hole, stays near 0 V. Raise it slowly to 12 V:
   +5V comes at 7.1 to 8.1 V (calculated) and reads 4.95 to 5.10 V. The supply shows under 0.05 A.
   - +5V above 5.2 V: the 12 V off at once, then check U1's pin 1. Supply at its limit: back to step 2.
   - +5V missing: check D3, R4, R5, U1 and L1.
5. **The three headers beside each other.** J18, the one nearest J1, reads the supply's 12 V between the
   two rows, J19, the third one, 4.95 to 5.10 V, and J20, between them, 0 V, as there is no Nano. **12 V on
   J20 would destroy the Nano:** if J20 reads anything, switch off and look for a bridge between J18 and
   J20.
6. **The e-stop input, without a sketch.** Nano out, 12 V on. The Nano's D2 hole reads under 0.1 V: an open
   line is a stop. Switch off, clip the stop lead, open, from the 5V hole through its 1 kΩ to J1 pin 6
   (ESTOP), and check that it touches no other pin. Switch on. Open: D2 under 0.1 V. Closed: 4.8 to 5.1 V.
   Open again: under 0.1 V. **Never leave the 1 kΩ out.**
   - D2 does not follow: check R1, R2, R3 and U2. Do not use the board in a Loaf until it does.
   - In both cases switch off and take the stop lead off again.

## USB and 12 V together

7. **USB alone.** Fit the Nano, its USB socket over the word "USB". From here on +5V and GND are at J19.
   Leave the two supply wires in J1, take their other ends off the supply, and clip the other 1 kΩ and the
   meter between those ends. USB in: +5V reads 4.3 to 4.9 V (calculated), and the meter under 0.6 V, as D3
   blocks. USB out, and take the 1 kΩ and the meter off.
   - The meter reads 2 V or more: D3 is shorted or turned round. This Slice would feed the Loaf from USB.
8. The wires back on the supply, 12 V, limit 0.5 A, output off. Oscilloscope on +5V, its ground on GND,
   single shot, trigger at 5.3 V. USB in, then the 12 V on: the peak stays under 5.5 V, and +5V then reads
   4.95 to 5.10 V. This once: normally the 12 V comes first. Switch the 12 V off, wait 10 s, and repeat
   with the trigger halfway between the two readings of +5V: it must fire, or the first result proves
   nothing.
   - Above 5.5 V: check R4 and R5, and until then never have USB and 12 V on together.
   - In both cases switch off and take the oscilloscope off.

## Functions

9. **LED and D2 with the sketch.** Switched off, clip the stop lead, open, from a +5V pin of J19 (the row
   nearer J1) through its 1 kΩ to J1 pin 6. The 5V hole of step 6 is taken by the Nano now. 12 V on, then
   USB. The LED is blue for a second, then red, and the sketch prints `D2:0`. Close the lead: green, and
   `D2:1`. Open it: red, and `D2:0`. Then switch off.
   - LED dark: check D1, and that the sketch uses D5. The number changes and the colour does not: the
     sketch.
10. **A load on +5V.** Switched off, the Nano out, 10 Ω at J19, from an odd pin (the row nearer J1) to the
    pin beside it (GND). Limit 0.5 A, 12 V on: about 0.5 A flows in the resistor (calculated). The supply
    itself shows only about 0.25 A. +5V stays at 4.9 V or more. U1 is on the back: stand the board on its
    edge, touching nothing. After a minute U1 is warm, not hot. Switch off and take the resistor off.
    - +5V sags: check L1, C3, C4 and the supply's limit.
11. **1.2 A through F1,** the most this board gives. Switched off, the Nano still out, 10 Ω at J18, from
    two odd pins (the row nearer J1) to the two pins beside them (GND), limit 1.5 A. 12 V on: about 1.2 A
    and 14 W (calculated). From J1 pin 2 to the resistor's plus the meter reads under 0.2 V. F1 is on the
    back, behind the bus socket: stand the board on its edge, touching nothing, and use an insulated tip.
    Leave it on for 10 minutes and stay beside it: F1 stays under 85 °C, my own limit, and the voltage does
    not climb. Switch off, let it cool, and take the resistor off.
    - The current falls by itself: F1 trips. Switch off, and check its solder joints. Do not test a short
      here.

## E-stop on the Loaf

12. The Loaf has passed its own page, its e-stop chain is fed, and no other Slice is in it. Switch off,
    supply wires and stop lead off, the Nano back in. Loaf off, its stop pressed, the slot guide on: seat
    the board so that pin 1 meets pin 1. Loaf on, then USB: LED red. Release the stop: green. Press it:
    red. USB out: the LED still follows the button. Loaf off.
    - LED green with the stop pressed: something holds the line up. Take the board out and repeat step 6.
    - Red whatever you do: measure ESTOP at the Loaf's J2 pin 6 first, then step 6.

## What you add

- **The e-stop stops nothing on this board by itself.** It only reaches D2. Your sketch must read it, and
  anything that can hurt (a motor, a heater, a valve) needs its own hardware stop as well.
- **The screw terminals go straight to the Nano's pins:** 0 to 5 V only, never 12 V, never mains.
- **Solder with everything off,** the Nano out and the board out of the Loaf. Then repeat step 2, and
  measure from each new supply wire to GND.
- **First power is again on the bench supply,** never in the Loaf, its polarity checked again, at 0.1 A,
  with the Nano out until +5V reads right. Raise the limit only to what your circuit should take.
- **Do not use D2 to D5 for your circuit:** e-stop, INT, SYNC and the LED. The 3V3 pin gives 50 mA at most.

**A board that passes this page is still not ready for** the circuit you build on it, more than 0.5 A from
+5V, or running unattended. Also not tested: SCL, SDA, INT and SYNC.

## Results

Write the values here, then make a [bench
record](https://github.com/feastorg/bread-infra/blob/main/spec/slice/bench-records.md) with the board's
stamp and the instruments.

| What (step first) | Expected | Read | Date |
| --- | --- | --- | --- |
| Board's stamp, sketch, instruments | | | |
| 2: 12V to GND / +5V to GND / U1 pin 1 to +5V | above 10 kΩ / above 1 kΩ / under 1 Ω | | |
| 4: +5V comes at / reads | 7.1 to 8.1 V / 4.95 to 5.10 V | | |
| 6: D2, line open / closed | under 0.1 V / 4.8 to 5.1 V | | |
| 7: 12V on USB alone, 1 kΩ | under 0.6 V | | |
| 8: peak on +5V | under 5.5 V | | |
| 10: +5V at 0.5 A | 4.9 V or more | | |
| 11: loss at 1.2 A / F1 after 10 minutes | under 0.2 V / under 85 °C | | |
| 3, 5, 9 and 12: as written | yes | | |
