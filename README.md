# Snap-together arm

<img src="images/fetch.gif" width="720" alt="A small desk arm picks a cork up from one side, swings round and sets it down in a saucer">

A small desk arm that opens its jaws up and down. Seven printed parts and four hobby servos snap together, and an ESP32 board with a thumbnail-size screen runs it. You drive it from your phone. The arm makes its own Wi-Fi network, so there's no app to install.

**It hasn't been tested with real servos yet.** The parts fit and the arm fetches its cork in simulation, and the program compiles and passes its own tests. Have someone qualified check the design and wiring before you use it.

**[Build it](BUILD.md)**: 18 steps with pictures, about 133 g of filament.

- Turns 170°, lifts, bends at the elbow and opens its jaws
- Saves up to 20 poses and plays them back
- Is meant to stop before it hits the desk or its own base
- Has a lid in two halves, so it closes around the cables
- Should lift about 20 g at full stretch: corks, pens and paper, not tools

## What you need

- 4 SG90 servos with their horns and screws
- An ESP32-C3 board with a 0.42" screen, such as the 01Space ESP32-C3-0.42LCD
- A SunFounder TS0185 servo board, or another PCA9685 board
- A 5 V, 3 A supply with screw terminals
- 5 jumper wires, 3 servo extension leads, 2 cable ties and some foam tape

You solder five wires. The [full list](BUILD.md#what-you-need) says what to look for, and [why the arm has a servo board](BUILD.md#why-a-servo-board).

## The wiring

<img src="images/wiring.png" width="760" alt="Wiring. The ESP32 board joins the servo board at 5V to V+, G to GND, 3V to VCC, 5 to SDA and 6 to SCL. The 5 volt supply goes to the green screw terminal. Turn, lift, elbow and jaw plug into channels 0 to 3.">

The servo board sticks to the back of the base. It shares two wires with the screen, so it needs no other pins.

## Print

PLA or PETG, no supports. Print the jaw first and try a servo horn in it.

| File | What's in it |
|---|---|
| [jaw.stl](print/jaw.stl) | The upper jaw. Print this one first |
| [all-but-jaw.3mf](print/all-but-jaw.3mf) | The other six parts on one plate |
| [base](print/base.stl), [left half of the lid](print/deck_left.stl), [right half](print/deck_right.stl), [turret](print/turret.stl), [upper](print/upper.stl), [forearm](print/forearm.stl) | The other six, one file each |

**Have the older one-piece lid?** Print just the two lid halves. They fit the same base. The old lid can't come off over the turret, so take the arm and turret off first.

## The program

It's in [firmware](firmware), for PlatformIO. There are two versions:

| Command | For |
|---|---|
| `pio run -t upload` | Servos on the servo board |
| `pio run -e direct -t upload` | Servos wired [straight to the ESP32 board](BUILD.md#without-the-servo-board) |

Each board makes up its own Wi-Fi password the first time it starts, and shows it on the screen.

To test the motion code on a computer, with no board:

```bash
c++ -std=c++17 firmware/test_host/test.cpp -o armtest && ./armtest
```

## The other arm

[snap-arm-cyberbrick](https://github.com/Nrico/snap-arm-cyberbrick) has two fingers that close sideways, runs on a battery and needs no soldering.

## The design files

`design/` holds the source of every part as plain text: the sizes, shapes and how they fit together. The parts were designed with Claude in its 3D Builds tool, and the text is written for that tool. To print, you only need the files in `print/`.

## License

[MIT](LICENSE). Build it, change it, share it.
