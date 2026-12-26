# LoRa Range Tester

A handheld tester that shows where a radio sensor would work. Carry it through the house, press the button at each place, and the screen says GOOD, FAIR, WEAK or NOTHING. It works with a [home receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway, and the receiver can pass the results on to [Boodskap](https://boodskap.io), an IoT platform. You can print and build it yourself.

![The range tester, with its screen showing a good place](docs/images/range_tester.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Answers one question:** would a sensor be heard here? It sends a real report at the power that our sensors start with, and reads how well the receiver heard it.
- **Tests both directions.** The receiver's answer has to come back too, and the weaker direction counts.
- **Keeps a list for you.** The result of each place goes to the receiver once, with its number. Results from places out of reach are kept and sent later.
- **One button.** Press to start and for each new place. Hold to switch off. It also switches itself off after five minutes.
- **Battery pack that snaps out** and charges from any USB charger. One charge should last about 40 hours of testing, or over a year of lying in a drawer. That is [worked out, not measured](#battery-life).
- **A good first build.** Four soldered connections to the screen, two to the button, and no resistors.

There is no solar panel, because it is used indoors and lies in a drawer the rest of the time.

## Contents

[How it fits together](#how-it-fits-together) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Using it](#using-it) · [Battery life](#battery-life) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the range tester on a table, showing the screen, the button, the radio and the battery pack](docs/images/cutaway.png)

![Exploded view of the range tester with its parts named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. The antenna, the magnetic contacts, the screws and the wires are left out. They show the hand-wired version. With the [circuit board](#circuit-board), the two radio boards sit side by side.

## Parts and cost

One tester costs about **₹2,350** in parts, plus about ₹230 for the case and assembly materials, before delivery. It needs a [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) (about ₹3,100) or a LoRaWAN gateway to talk to. Prices were seen in December 2026, and those marked "est." are estimates.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,350** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 1 | 339 |
| OLED screen 0.96 inch, 128 × 64, I2C, 4 pins, SSD1306 ([Probots](https://probots.co.in/0-96-inch-128-x-64-spi-i2c-4pin-oled-blue-display-module-ssd1306-controller.html), ₹209 plus GST) | 1 | 247 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 1 | 149 |
| Push switch 12 × 12 × 7.3 mm with a square stem, sold in packs of 5 to 10 | 1 pack | 50 |
| TP4056 charger board, USB-C, with protection ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 1 | 18 |
| **Case and assembly** | | **230 (est.)** |
| PETG filament, about 70 g | | 90 |
| M2.5 × 8 mm screws: 6 pan head, 4 countersunk | | 40 |
| Thin wire, heat-shrink, foam tape, glue | | 100 |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

If you use the circuit board, add the board and its small parts, listed in [its parts list](hardware/pcb/fabrication/range_tester_parts_list.csv), four M2 × 5 mm screws, and ready-made leads for the plugs: JST PH 2-pin, XH 2-pin and XH 4-pin. We have no price for these yet.

You also need a soldering iron, a multimeter, a USB-C cable and a USB charger.

**Measure the screen, the switch, the charger board and the contacts before you print.** Shops rarely state their sizes, and ours are the usual ones. If yours differ, change the sizes at the top of the files in [`hardware/source`](hardware/source).

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. [The 3MF file](hardware/range_tester_plate.3mf) holds all six parts on one plate. [The STEP file](hardware/range_tester.step) and [the parametric source](hardware/source) are there for changes.

| File | Copies | Notes |
|---|---|---|
| `case` | 1 | |
| `lid` | 1 | Prints face down, so the bed gives it its finish |
| `clamp` | 1 | Holds the screen and the switch under the lid |
| `button` | 1 | 0.12 mm layers. A bright color looks good |
| `pack_shell`, `pack_cover` | 1 each | One more of each for a spare battery pack |

Use PETG or ASA, a 0.4 mm nozzle, 0.2 mm layers and 4 walls. PLA is not a good choice, because the charger gets warm and the pack's latch bends often. Print `button` first and try it on the switch.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

**Cut one pin before you join the two boards.** By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a small button of its own on D0. The tester's button would work with them, but the cut keeps D0 for our button alone, and we do it on every sensor.

1. Find D0 on the XIAO: the first pin on the left, with the USB socket at the top. Cut that pin flush with its black strip, so that it can't enter the radio board. If the strip isn't soldered yet, pull that one pin out instead.
2. Solder the button's wire to D0 on the XIAO itself, and the battery lead to the BAT pads underneath. Then plug the radio board on.
3. With no battery and no USB, measure between D0 and 3V3. If the meter shows about 10 kΩ, the pin still touches the radio board.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Pack +, through the contacts | XIAO BAT+ pad |
| Pack −, through the contacts | XIAO BAT− pad |
| 3V3 | Screen VCC |
| GND | Screen GND, and one leg of the switch |
| D6 | Screen SDA |
| D7 | Screen SCL |
| D0, on the XIAO itself, with its pin cut | The other leg of the switch, on the opposite corner |

In the pack: cell red to B+ and black to B− on the charger board, then OUT+ and OUT− to the flat half of the contacts.

The radio uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#lora-range-tester).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The screen, the switch and the battery pack get plugs. Hand wiring stays the other way to build it.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/range_tester_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What the board changes in the circuit:** a transistor (Q1) protects the XIAO from a reversed battery, and two capacitors steady the radio's supply. D0 does not reach the LoRa board, so there is no pin to cut. The button on the LoRa board does nothing.

| Plug | Goes to |
|---|---|
| `J1` BATTERY, JST PH 2-pin | The spring half of the contacts in the case. Check + and − with a meter, because ready-made leads differ |
| `J2` BUTTON, JST XH 2-pin | Two opposite legs of the switch, either way round |
| `J3` SCREEN, JST XH 4-pin | The screen's GND, VCC, SCL and SDA. Go by the names, because screens are sold in different orders |

**To order it,** send [the Gerber files](hardware/pcb/fabrication/range_tester_gerbers.zip) to a board maker: 2 layers, 1.6 mm, lead-free finish. The maker can also fit the small parts from [the parts list](hardware/pcb/fabrication/range_tester_parts_list.csv) and [the placement file](hardware/pcb/fabrication/range_tester_placement.csv). Fill in the shop's part numbers yourself, and check each part's direction in the maker's preview. The plugs and the radio boards are soldered by hand.

**To build it:**

1. Solder the small parts, then the three sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on, with its USB socket at the end marked USB and the wires through the two inner holes. Check that the wires touch nothing else, solder the 14 pins and the two wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board. Fit the antenna, and plug the board on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins.
4. Check with a meter, with no battery and no USB, that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and [load the program](#loading-the-firmware). There is no room for a USB plug once the board is in the case.
6. Unplug USB. Lay the wires from the contacts through the notch in the board's edge, and fix the board on the four posts in the case. **M2 × 5 mm is the longest screw that fits:** a longer one can come through the floor.
7. Plug in the button, the screen and the battery lead. Keep the wires out of the way of the clamp, and close the lid.

We checked in the 3D model that the board fits between the case, the clamp and the switch. The heights of the bought radio boards and their sockets are our estimate, so measure yours before you order. The board can be changed in KiCad 9: open `range_tester.kicad_pro` in [`hardware/pcb`](hardware/pcb), or see [the schematic](hardware/pcb/fabrication/range_tester_schematic.pdf). The 3D models of the standard parts come from KiCad's library (CC BY-SA 4.0, with an exception for designs).

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **U8g2**.
3. Open `firmware/range_tester`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

Close the Serial Monitor before you test: while it is open, the tester waits for settings.

The receiver needs the version from 25 December 2026 or later to show the names of the readings.

## Assembly

![Underside of the lid, with the screen and the switch held by the clamp](docs/images/lid_underside.png)

Test everything on the table first, on USB power and without the battery.

With the circuit board, follow [its own steps](#circuit-board) in place of the radio's wiring here: fit leads with plugs in step 1, and skip step 8 except for the antenna.

1. Hand-wired: cut the D0 pin and check it, as described under [Wiring](#wiring). Solder thin wires, about 8 cm long, straight to the screen's four pins and to two opposite legs of the switch. Do not fit a pin header: it is too tall.
2. Lay the lid face down. Drop the button into its hole, rim up.
3. Lay the screen face down over the window, and line up the lit area through it. Two thin strips of double-sided tape on the edge of the glass hold it.
4. Put foam tape about 1 mm thick on the clamp's two rails. Set the switch between the two small fences, stem up, with its legs in the slots.
5. Turn the clamp over onto the lid, so that the stem goes into the button, and fix it with three pan head screws. Tighten gently, because the screen is glass. The button should click.
6. Glue the spring half of the contacts into the tower in the case, and lead its wires into the electronics bay.
7. Build the pack: tape the cell and the charger board into the shell, solder them, glue the flat half of the contacts into the cover, and close it with three screws. **Before you glue the contacts, check with a meter that plus meets plus, and that the magnets attract.**
8. Fix the radio stack on the right side of the bay with foam tape. Stick the antenna flat along the long wall behind the screen, away from the battery.
9. Close the lid with four countersunk screws, and snap the pack in.

![The pack lifted out, and the lid raised](docs/images/pack_out.png)

The pictures are drawn from the 3D model. Bought parts are simplified, and wires are left out.

## Using it

1. Put the receiver where it will stay, and switch it on.
2. Press the tester's button for a moment, until the screen lights.
3. Go to the first place. Hold the tester where the sensor would be, with your hand on the battery side.
4. Press the button, stand still for 15 seconds until five bars are drawn, and read the word.
5. Go to the next place, and press again.
6. Hold the button for two seconds to switch it off.

![Four screens: good, fair, weak and nothing](docs/images/screens.png)

| Screen | Meaning | What to do |
|---|---|---|
| **GOOD** | All tests answered, at least 10 dB to spare | Put a sensor here |
| **FAIR** | At most one missed, at least 4 dB to spare | It will probably work. A metre to the side may be better |
| **WEAK** | Some answers got through | Look for another place, or move the receiver |
| **NOTHING** | No answer | Is the receiver on, and have both the same key? If so, this place is out of reach |

- **dB to spare** is how much weaker the worst of the last five tests could have been and still be read. Closing a door or a person in the way often costs 5 to 10 dB. More than about 20 is never shown for a home receiver, because the radio cannot measure higher.
- **There** is how well the receiver heard the tester, **Back** how well the tester heard the answer: the signal above the noise. Below 0 is normal for LoRa.
- **The bars** are the last five tests: full when answered, empty when missed. The dot shows that it is sending.

A sensor that is heard badly raises its power by itself, by up to 6 dB over what is tested here. So a GOOD place has something in hand, as long as the sensor is not inside a metal box, a fridge or a tank.

### What it reports

| Name | Meaning |
|---|---|
| `count` | The number of the place. 0 only says that the tester is still there |
| `signal_noise_db` | The signal at that place: the average of the last tests, in the weaker direction. Missing when nothing was heard there |
| `battery_mv`, `battery_low` | its battery |

Places count from 1 each time it is switched on, and place 1 is where you switched it on. Write down which number was which room.

While it rests, it reports every 12 hours. That is its only setting, `period_s`, and it can be changed on the receiver's web page, from a LoRaWAN gateway and over USB. For USB, take the lid off (and the circuit board out, if you use one), open the Arduino IDE's Serial Monitor with line ending "New Line" and type `help`.

### To charge it

Press the latch at the pack's end and lift the pack out. Connect any USB-C cable and charger. It can also be charged in place. A full charge takes about two to three hours. Some of these charger boards do not work with a USB-C to USB-C cable: use a USB-A to USB-C one then.

## Battery life

These are estimates for a new 1800 mAh cell, of which about 1500 mAh are used. Nothing has been measured.

| | About |
|---|---|
| Testing: screen 20 mA, radio 10 mA, chip 5 mA | 35 mA, so about **40 hours** |
| Resting: chip and radio, screen asleep, looking at the button ten times a second | 1 to 2 mAh a day |
| The cell's own loss, taken as 3% a month | 1.8 mAh a day |
| Resting, together | 3 to 4 mAh a day, so **over a year** |

An hour of testing uses about as much as ten days in the drawer. Some screen modules draw more while asleep than others. Lift the pack out if it will not be used for months.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there. For US915, change `LORAWAN_TEST_DATARATE` too.

1. Connect the tester by USB and type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.

It then asks the network how well the gateway heard it (a "link check"). There are three tests for each place, ten seconds apart. Only the direction to the gateway is measured, but an answer has to come back. Every answer takes the gateway's time, and The Things Network's fair use allows only a few a day, so test a handful of places a day there. On your own network server there is no such limit, apart from your country's radio rules.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 720}` | `00 01 80 A3 05` | Minutes between the usual reports, 1 to 720 |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

## Limits and cautions

- **A test is a moment, not a promise.** Rain, furniture, a full water tank or a neighbor's radio change the signal. Test at another time of day before you drill holes.
- **It tests its own antenna,** in your hand. A sensor's antenna sits in another case and may do better or worse.
- **When nothing comes back,** it cannot tell which direction failed.
- **It keeps the radio channel busy** for about a sixth of the time while it tests. Other sensors on the same receiver may have to repeat a report, which they do by themselves.
- **Range** has not been measured yet. That is what this tool is for.
- **Battery.** Charge the pack where you can see it, on a hard surface, at room temperature. Do not use a swollen, dented or unprotected cell. Do not carry a loose pack with keys or coins, because its contacts are live. For beginners: solder and test on USB power, and let someone experienced help with the lithium cell.
- **For the hand, not the wall.** The case has no holes for wall screws. The latch of the battery pack was simulated and not tried, so print one pack first and try it.
- **Dry places only.** The case does not keep out water.
- **Privacy.** Reports to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the LoRa range tester and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 160 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This repository is meant as a starting point that a company can take further.

- **Still untested:** everything physical, the circuit board included. First print one, then compare its readings with a second unit side by side, measure the current while testing and resting, and check the verdicts against real sensors that are left in place for a week.
- **Calibrate the verdicts.** The 10 dB and 4 dB limits in [`range_logic.h`](firmware/range_tester/range_logic.h) are engineering judgment. Field data from different houses should set them.
- **Hardware:** the [circuit board](#circuit-board) here still carries bought radio boards. The next step is one board with its own certified radio module, the screen, the switch and the charger, with a proper battery gauge and a known sleep current. A cover glass over the screen, a molded case, and a drop test.
- **Antenna:** measure and tune it in the final case and in a hand.
- **Features worth adding:** room names on the tester, a map or a report in an app, and a log for installers.
- **Security:** a key of its own for each unit, set at the factory, in place of one shared `LINK_KEY`, and signed firmware updates.
- **Approvals to look at,** with a test laboratory: in India, WPC equipment type approval for the radio, BIS registration for the battery (IS 16046) and for the electronics where it applies, and e-waste and battery waste rules. Elsewhere, for example CE marking with EN 300 220 in Europe or FCC Part 15 in the USA. For shipping cells, UN 38.3. For the LoRaWAN name, certification by the LoRa Alliance.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/range_tester`](firmware/range_tester) | The program. `range_tester.ino`, `range_logic.h` and `screen.h` belong to the tester. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the parametric source. [`pcb`](hardware/pcb) has the circuit board: KiCad project, files for the board maker, schematic |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) (MIT) and [U8g2](https://github.com/olikraus/U8g2_Arduino) (BSD 2-clause; its fonts have their own free licenses).
