# Tank Sensor

A small solar water tank sensor that you can print and build yourself. It sits on top of the tank through a 35 mm hole, measures the water with ultrasound, and sends the level by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway.

![The tank unit on a tank lid, beside the receiver](docs/images/hero.jpg)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Small.** The tank unit is about 74 × 46 mm and stands about 53 mm above the lid.
- **For tanks that fill high.** The probe reads from 3 cm, so the water may come within about 10 cm of the lid.
- **Runs on sunlight.** A 68 × 37 mm solar panel charges a 500 mAh lithium battery inside.
- **Works with the home receiver.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) takes up to 64 sensors, shows the levels on its display and web page, and passes them on to [Boodskap](https://boodskap.io), an IoT platform, if you want.
- **Works with LoRaWAN too.** Each sensor can use the home receiver or a LoRaWAN gateway, and you can switch it later without opening it.
- **Settings by radio.** The tank's size and the time between readings can be changed from the receiver's web page or from the gateway.

```mermaid
flowchart LR
  A[Tank sensor] -- LoRa --> R[Home receiver]
  B[Tank sensor] -- LoRa --> R
  C[Tank sensor] -- LoRaWAN --> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly-and-mounting) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging)

## How it fits together

![Cutaway of the tank unit on a lid](docs/images/cutaway.png)

![Exploded view of the tank unit with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified.

## Parts and cost

One tank unit costs about **₹3,700** in parts, plus about ₹590 for the case and assembly materials, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. These are Indian shop prices with GST, seen in December 2026, so check them before you order.

| Part | Qty | About ₹ |
|---|---|---|
| **Tank unit** | | **3,695** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| DFRobot A02YYUW (SEN0311) waterproof ultrasonic probe, UART version ([ElectronicsComp](https://electronicscomp.com/dfrobot-a02yyuw-waterproof-ultrasonic-sensor)) | 1 | 1,660 |
| JST PH 2.0 plug and socket with wires, 4-pin, to match the probe's plug | 1 | 30 (est.) |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| S8550 or BC327 transistor, 4.7 kΩ, 100 kΩ, 100 µF 10 V | 1 each | 30 (est.) |
| **Case and assembly** | | **590 (mostly est., enough for a receiver case too)** |
| ASA filament, about 100 g | | 110 |
| M3 × 14 mm stainless screws with stainless lock nuts, for the probe (2) | | in the line below |
| M2.5 × 12 mm countersunk screws with nuts (4), M2.5 × 10 mm pan head screws (4), M2.5 × 14 mm pan head screws (3, for the tray) | | 120 |
| Neutral-cure silicone, foam tape, cable ties, thin wire, heat-shrink | | 300 |
| EPDM rubber sheet, 2 mm, for the gasket | 1 | 60 |

You also need a soldering iron and a 35 mm hole saw.

**A cheaper probe.** If your water always stays 30 cm or more below the lid, a JSN-SR04T for about ₹400 does it too, and the unit costs about ₹2,400. [`hardware/jsn_probe`](hardware/jsn_probe) says what changes. The board and the rest of the case are the same.

## Printing

Print [`probe_holder`](hardware/stl/probe_holder.stl) first and try your probe on it. The two ears should meet the two holes, and the rubber sleeve of its cable should lie in the groove. The sizes come from the maker's drawing, and no probe has been tried on it yet.

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up. The two 3MF files in [`hardware`](hardware) hold whole plates for a 256 mm bed, with the receiver's case on them too, and [the STEP file](hardware/tank_sensor_and_receiver.step) is there for changes in CAD.

| File | Copies | Supports |
|---|---|---|
| `base_and_neck`, `hood`, `tray`, `sunshade`, `wire_sleeve`, `probe_holder`, `cable_plug` | 1 each | No |
| `spacer_print_4` | 4 | No |
| `gasket_optional_TPU` | 1 | No, print in TPU instead of cutting rubber |

Use ASA for the parts that stand in the sun, a 0.4 mm nozzle, 0.2 mm layers, 4 walls and 30 to 40% infill. Print the spacers and the cable plug solid.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagrams.pdf) for printing, together with the receiver's.

![Tank unit wiring diagram with every part named](docs/images/tank_unit_wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Transistor emitter | XIAO 3V3 |
| Transistor collector | Probe VCC (pin 1) |
| Transistor base | D0 through 4.7 kΩ, and 3V3 through 100 kΩ |
| Probe GND (pin 2) | GND |
| Probe RX (pin 3) | D6 |
| Probe TX (pin 4) | D7 |
| 100 µF capacitor | Across the probe's VCC and GND, stripe to GND |

Go by the pin names on the probe's plug, not by wire colors. Sockets with wires are sold in either order, so check each wire with a meter.

**Cut the XIAO's D0 pin before you join the boards.** The radio board has a button from D0 to GND and a 10 kΩ resistor from D0 to 3V3. If somebody presses that button, it shorts the pin. Cut D0 flush with the black strip (the first pin on the left with the USB socket at the top), and solder the wire for D0 to the XIAO itself. With no battery and no USB, and before the transistor is wired, a meter must not show about 10 kΩ between D0 and 3V3.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them. Transistor pin orders differ between makers, so check the datasheet for yours.

**Use 4.7 kΩ at the transistor's base, not 1 kΩ** as an earlier version said. The 100 µF capacitor is empty at the start of each measurement. With 1 kΩ, filling it could pull up to about 0.8 A for a moment, more than the XIAO's 3.3 V supply is made for. With 4.7 kΩ the transistor limits this to about 0.05 to 0.17 A, depending on the one you get, and the probe still gets the 8 mA or so that it needs. These are calculated values, not measured ones. A unit that is already built with 1 kΩ is worth changing.

## Circuit board

The pictures of the board are [at the top of this page](#tank-sensor).

This board can replace the wiring above. The radio boards are the same bought ones, simplified in the pictures, and the program does not change. The probe's lead is soldered to four holes in it.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/tank_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, [the schematic](hardware/pcb/fabrication/tank_sensor_schematic.pdf), [the files for the board maker](hardware/pcb/fabrication/tank_sensor_gerbers.zip), the parts list and the placement file. Order 2 layers, 1.6 mm, with a lead-free finish. Fill in the shop's part numbers yourself, and check each part's direction in the maker's preview.

**What differs from the wiring above**

- The board has a transistor (Q1) that protects the XIAO from a reversed battery. Check the plug with a meter all the same.
- Two ceramic 47 µF capacitors take the place of the 100 µF one.
- Version 0.2 of the board has 4.7 kΩ at the transistor's base (R4), as above. Version 0.1 had 1 kΩ.
- The XIAO's D0 does not reach the radio board, so there is no pin to cut. Never plug the two boards onto each other here.
- The battery's plug is a JST PH with 2 pins, the panel's a JST XH with 2 pins, and the heat switch's a JST XH with 3 pins, of which the outer two are used. The plug pair in the parts list above is another type.

**Building it**

1. Solder the small parts, or have the board maker do it, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and the two wires, and cut everything below the board to 2 mm or less.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Solder the probe's lead: V+ to the probe's VCC, G to its GND, TR to its RX, EC to its TX. (TR and EC stand for the trigger and echo of the [cheaper probe](hardware/jsn_probe).)
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB first, without the battery, and load the program. Then unplug USB, check the battery's polarity, and plug it in.

> [!WARNING]
> Two steel screw heads of the tray lie only about 0.3 mm from pins under this board. **Stick insulating tape over the tray's screw heads first**, and cut every pin to 2 mm or less. Otherwise the pins can short. Do not use board files from before 25 December 2026, 23:45 India time: in those, two pins touched the heads.

Stick the board to the tray with 2.5 mm foam tape that does not conduct. Then stick a piece of soft foam, about 10 x 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. That keeps it clear of the sunshade's nuts too. The closed hood should press on it lightly and keep the board down. By our 3D model the gap to the hood's roof is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker. The tray's cable ties do not reach round this board. Put no screws there, because the battery is right below. It needs the hood from this repository in its present height (38.4 mm as printed). The older one was 3 mm lower. Measure your kit before you order: the height of the LoRa board's sockets and the length of its pins are our estimates.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/tank_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

Every sensor gets this same program: each one takes its own number from its chip. Within about a minute the receiver should show the first reading.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Assembly and mounting

Test everything on the table first, then close it up. Finish the soldering before the battery goes into the case. If you have to change the battery's plug, cut and join one wire at a time, so that the two never touch.

1. Let the 4-wire lead with the socket hang down into the neck, so that the socket ends about 2 cm above the neck's lower end. Lay the wires in the channel and fill the neck's top round them with neutral-cure silicone. Let it cure for a day.
2. Tape the battery to the base with the heat switch touching it, then fix the tray over them with the three 14 mm screws. Shorter ones hardly reach the base.
3. Stick the radio boards to the tray with foam tape that does not conduct. One cable tie through the two slots under them holds them as well. Leave the other two slots empty: the battery bay's wall blocks the way below them.
4. Stick the LoRa antenna flat inside the hood's long wall.
5. Screw the sunshade to the hood, bond in the panel, and seal its edge, the wire sleeve and the screws.
6. Check with a meter that the battery's plus goes to BAT+. These plugs are sold with either wire order, and a reversed battery can destroy the board or catch fire. Then plug it in and close the hood with four 10 mm screws.
7. Take the lid off the tank and put it on the ground. Choose a flat part, well away from the tank's wall and from the inlet pipe, because the probe sees a wide cone (the maker says 60°). Drill a 35 mm hole and wash off the chips.
8. Fit the gasket, push the neck through, and hand-tighten the probe holder from below. It is also the nut. The lid can be about 2 to 8 mm thick.
9. Join the probe's plug to the socket and push both up into the neck. Slip the cable plug over the cable, press it into the neck's end, and cover it with silicone.
10. Screw the probe to the holder with the two M3 screws and lock nuts, eyes down and cable toward the neck. Coil the spare cable on top of the plate and tie it through the slots, where the probe cannot see it.
11. Let the silicone cure for a day before you put the lid back.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Open the card's settings and give it a name and the tank's size in litres.
3. When the tank is empty and when it is full, press **Use the reading of now** beside the matching distance, or type in the two distances.

The sensor takes new settings with its next report and sends a fresh reading a few seconds later. It reports:

| Name | Meaning |
|---|---|
| `level_percent` | 0 to 100, left out when there is no echo |
| `volume_litres` | from the level and the tank's size |
| `distance_mm` | sensor to water |
| `temperature_c` | inside the sensor's housing |
| `battery_mv`, `charging`, `battery_low` | its battery |

The receiver can pass these on to Boodskap, where each becomes a Signal. Its README says how.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings. Close the Serial Monitor and the sensor starts again with them. While it uses the home receiver, the receiver's web page can change them too.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

### 1. Give the sensor its keys

Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:

```
joineui 0000000000000000
appkey  <the 32 digits from the network server>
link lorawan
```

You can also set your own `deveui`. For LoRaWAN 1.1, add the `nwkkey` too. Close the Serial Monitor and the sensor restarts and joins. Type `help` for all the commands.

A sensor that has its keys can also be moved later from the receiver's web page: in the sensor's settings, choose **A LoRaWAN gateway**. If it cannot join in six tries, it comes back to the receiver by itself.

### 2. Add the payload formatter

Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.

### 3. Pass the readings on

Boodskap accepts The Things Stack's custom webhook and ChirpStack's HTTP integration, both as JSON, and names the Thing after the DevEUI. Follow the LoRaWAN steps in your Boodskap Space for the address and the authorization header.

### Changing settings from the gateway

Send a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 15}` | `00 01 88 0E` | Minutes between readings, 1 to 720 |
| `{"empty_mm": 1300, "full_mm": 300}` | `00 02 A8 14 03 D8 04` | Sensor to water when empty and when full |
| `{"capacity_litres": 1000}` | `00 04 D0 0F` | The tank's size |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Limits and cautions

- **Water only.** The electronics are not made for petrol, diesel, solvents or gas. Do not drill or fit this on a tank that has held them.
- **Nearest reading.** The probe reads from 3 cm. Its face hangs about 45 mm below the underside of the lid, so keep the highest water at least 10 cm below the lid.
- **Warm air.** Sound is faster in warm air. The probe's maker does not say whether it corrects for that. If it does not, a reading can be off by about 2% for every 10 °C. Set empty and full on an ordinary day.
- **Supply voltage.** The maker asks for 3.3 to 5 V. The probe gets the XIAO's 3.3 V through a transistor, which takes a little off. We expect a few hundredths of a volt, so try it on the table first.
- **Battery.** Do not use a swollen, dented or unprotected cell. The heat switch acts only on solar charging, not on USB charging.
- **Drinking water.** Filament and ordinary silicone are not certified for contact with drinking water. The neck and the probe hang above the water, but condensation can drip from them.
- **Upright tanks.** The level is worked out for a tank of even width. A lying cylinder needs another formula.
- **Range and battery life** have not been measured. The estimate is about 3 mAh a day with the home receiver, or roughly four months without sun. LoRaWAN over a long distance uses more.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules. Selling these units would need equipment type approval.

## Packaging

![The open box from above, with the tank sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 180 x 170 x 135 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/tank_sensor`](firmware/tank_sensor) | The program. `tank_sensor.ino` and `tank_math.h` are about tanks. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the 3D design's source |
| [`hardware/jsn_probe`](hardware/jsn_probe) | What changes with the cheaper probe |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad project, files for the board maker, parts list |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too. The board's STEP file contains 3D models of standard parts from KiCad's library, which is CC BY-SA 4.0 with an exception for use in designs.
