# What to bring

One bag on the train, so this is the short list. Low voltage only: the big bench supply
stays home. Check with the maker space ahead of time about what they have (bottom).

## Boards and parts

- All eight CLUE boards: one each for the four students and me, three spares.
- The Adafruit order: sensors, encoders, cap touch, haptic drivers and motor discs, NeoPixel
  rings and sticks, NeoDrivers, the LED matrix, battery holders, LiPo batteries, the 5 V
  supply, alligator clips, conductive fabric, flux pen, and eight STEMMA QT cables (five
  50 mm, three 400 mm).
- The Digi-Key order, for what Adafruit had run out of: five 200 mm STEMMA QT cables, four
  STEMMA QT to male header cables for breadboards, the 2.1 mm barrel jack to screw
  terminal adapter that lets the 5 V supply feed a NeoDriver's terminal block, and the
  AMG8833 thermal camera. If its board has no STEMMA QT connector, solder one of the
  header cables to it before the trip: black to ground, red to 3 V, blue to SDA, yellow
  to SCL.
- A Feather board to charge the LiPo batteries: the CLUE has no charging circuit, and a
  Feather charges whatever is plugged into its battery jack over USB. Most Feathers charge
  at 100 or 200 mA, so a 1200 mAh battery takes six to twelve hours: charge all four
  before the trip.
- The rovers, built and bench checked, each with its motor board, distance sensor and
  4×AA holder, and AA batteries: four per rover plus a spare set each.
- The maze: the foam board panels cut to size and flat in a folder, painter's tape and
  hot glue. [`WEEK.md`](WEEK.md) has the sizes.
- Hookup wire: the NeoPixel rings and sticks have solder pads, not connectors.
- USB-C to micro-USB data cables, one per person plus spares, and two USB-A to micro-USB
  for any older laptop. The CLUE's port is micro-USB. Test and mark each one: a
  charge-only cable cost half an hour on day one.
- AAA batteries: three per holder plus a spare set.
- A little kit: resistors, a few LEDs, jumper wires, a half-size breadboard or two.
- Double-sided foam tape, velcro, zip ties, rubber bands: how projects get held together.
  The CLUE has no mounting holes; the only holes are the five ring pads on its bottom
  edge, which are live pins, so only nylon screws go through those.
- A roll of 6 mm Kapton tape, in case a board still jams when touched: a strip over the
  small gold fingers between the big rings covers the I2C lines that run out there.

## Tools

- Soldering iron with stand and tip cleaner, lead-free solder. Flux pen is in the order.
- Flush cutters, wire strippers, small pliers, tweezers, small screwdrivers.
- Multimeter.
- Moku with its power supply and probes, for the scope and signal generator demos.
- Safety glasses for whoever is at the iron.

## Computer and demo

- Laptop and charger, with the Arduino IDE, the nRF52 board package, the Arcada
  "install all" and every sensor's library already installed and tested against a board.
- A USB stick with both plugs (USB-C and USB-A) holding the IDE installers and the board
  package, for the student whose
  download fails. The board package alone is a big download on shared wifi.
- Projector adapter (HDMI, USB-C), and the slides: quaternions, PCBs.
- TechDisc, charged, with the phone and app for the demo.
- Phone with the Bluefruit Connect app, as a second way to poke at a board over BLE.

## Ask the maker space beforehand

- 3D printers and filament, for project housings. Bring a few STL files ready to go.
- Soldering stations and a bench supply, so the iron and Moku can stay light.
- Wifi that can handle a room of IDE downloads, enough power strips, and how the
  projector connects.

## Leaving at home

- The big power supply.
