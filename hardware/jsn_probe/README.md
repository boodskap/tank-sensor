# With a cheaper probe

A JSN-SR04T or AJ-SR04M (board and round waterproof probe, about ₹400) can take the place of the A02YYUW. It cannot measure closer than about 20 to 25 cm, so **use it only if the water always stays 30 cm or more below the lid.** Above that, it gives wrong readings or none.

The circuit board, base, hood, tray and sunshade stay the same. These things differ:

- **Print** `lid_nut.stl` in place of `probe_holder` and `cable_plug`. Print `00_fit_gauge_print_first.stl` before anything else: the probe should slide through it, with its collar in the step. The probe's size came from sellers' pages.
- **Probe.** Set it in the neck with neutral-cure silicone, collar flush with the end, and let it cure for a day. Its cable goes up through the neck.
- **Its board** goes on the tray beside the radio boards, on foam tape that does not conduct. A piece of soft foam between it and the hood keeps it down.
- **Program.** In `config.h`, set `SENSOR_SENDS_SERIAL` to 0 and `SENSOR_NEAREST_MM` to 200. Set the distance for a full tank to 250 mm or more.
- **Wiring** as below. On the circuit board: V+ to 5V, TR to Trig, EC to Echo, G to GND.

| From | To |
|---|---|
| Transistor collector | Sensor board 5V |
| Sensor board Trig | D6 |
| Sensor board Echo | D7 |
| Sensor board GND | GND |

![Wiring with the JSN-SR04T](wiring.png)

Like the rest, this has not been tried on real hardware. Have someone qualified check it before you use it.
