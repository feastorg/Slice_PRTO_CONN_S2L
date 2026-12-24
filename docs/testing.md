---
title: "Testing Instructions"
description: "First checks for the terminal connector prototyping slice."
---

No board has been built, so there are no bench records yet, and there is no
firmware to test.

## First board

1. Before power, without the Nano: no short from +12V or +5V to GND.
2. On 12 V, still without the Nano: +5V reads 4.9 to 5.1 V.
3. Fit the Nano and load a sketch that prints D2, read with
   `pinMode(2, INPUT)` and no pull-up. With the e-stop line open or
   low it reads LOW, with 5 V on the line HIGH.
4. Light D1 from D5.
5. With a meter: pin 2 of every terminal J2-J17 is GND.
6. Take the 12 V off, join 1 kΩ from +12V to GND and plug USB into the Nano. +12V reads under
   0.6 V: D3 blocks.
7. Take the 1 kΩ off and leave USB in. Switch the 12 V on, with an oscilloscope on +5V: the peak stays
   under 5.5 V.
8. Unplug USB. On 12 V, J18 reads the bus voltage. Load it with 1.2 A: it drops by less than 0.2 V.
