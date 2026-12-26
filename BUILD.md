# Build the snap-together arm

18 steps, from bare printed parts to a four-servo desk arm with its own little screen. The parts and servos snap together. The only screws are the four small ones that come with the servos. You solder five wires.

**This arm hasn't been built and tested yet.** The steps come from the 3D model and simulation, so a fit may need adjusting. The two-piece lid is newer than the rest and hasn’t been printed yet. Have someone qualified check the design and wiring before you use it.

- [What you need](#what-you-need)
- [Measure, then print](#measure-then-print)
- [Build the base](#build-the-base)
- [Add the turret and servo board](#add-the-turret-and-servo-board)
- [Build the arm](#build-the-arm)
- [Put it together](#put-it-together)
- [First run](#first-run)
- [If something's off](#if-somethings-off)
- [Load the program](#load-the-program)
- [Without the servo board](#without-the-servo-board)

## What you need

<img src="images/printed-parts.png" width="640" alt="The printed parts: base, two-piece lid, turret, upper arm, forearm and upper jaw">

| Qty | Part | What to look for |
|---|---|---|
| 4 | SG90 micro servo | 180°, plastic gears. Each bag should hold a straight two-arm horn about 32 mm long, and small screws. |
| 1 | ESP32-C3 board with 0.42" OLED | 01Space ESP32-C3-0.42LCD or a look-alike, about 24.8 × 20.5 mm |
| 1 | Servo board | [SunFounder TS0185](https://www.digikey.com/en/products/detail/sunfounder/TS0185/18668613), or another PCA9685 board with the same pin labels |
| 1 | 5 V supply, 3 A | The kind with a barrel plug, and a barrel-to-screw-terminal adapter |
| 5 | Female jumper wire, 20 cm | Five colors |
| 3 | Servo extension lead, 15 cm | For the arm's cables, where they're too short |
| 2 | Small cable tie | About 2.5 mm wide |
| 1 | Foam tape, double-sided | About 3 mm thick |
| 133 g | PLA or PETG | An estimate for all seven parts |
| 1 | USB-C data cable | To load the program |

**Tools:** a small slim Phillips screwdriver, a small flat screwdriver, a soldering iron and solder, calipers, side cutters and a multimeter.

### Why a servo board?

The ESP32 board could drive four servos on its own. The trouble is power. On the 01Space board, everything on the 5V pin comes in through one small diode by the USB socket, and four servos starting together can ask for far more than it's meant to carry. The servo board has its own screw terminal, so that current never goes through the ESP32 board. It also gives you plugs in place of a hand-soldered strip.

You can still build it [without one](#without-the-servo-board).

## Measure, then print

Copies of the SG90 differ by a few tenths of a millimeter. Measure yours first. If a size is off by more than 0.2 mm, change it in the design before you print.

| Measure | Design uses |
|---|---|
| Servo case | 22.8 × 12.2 mm |
| Servo, over the ears | 32.2 mm |
| Ear thickness | 2.5 mm |
| Horn, tip to tip | 32 mm |
| Horn width at the middle | 5.8 mm |
| Horn arm thickness | 1.6 mm |
| Horn hub | 7.0 mm across, 3.9 mm tall |
| ESP32 board | 24.8 × 20.5 mm |

**Print the jaw first.** Print `jaw.stl` alone and press a horn into it. It should click in and sit flat. If it fits, print the other six: `all-but-jaw.3mf` has them on one plate. Nothing needs supports.

<img src="images/print-plate.png" width="520" alt="How the seven parts sit on a 256 mm plate">

| File | Size | Walls | Infill |
|---|---|---|---|
| base.stl | 104 × 104 × 32 mm | 3 | 20% |
| deck_left.stl | 104 × 52 × 24 mm | 3 | 25% |
| deck_right.stl | 104 × 52 × 24 mm | 3 | 25% |
| turret.stl | 54 × 54 × 36 mm | 3 | 30% |
| upper.stl | 71 × 40 × 8 mm | 4 | 30% |
| forearm.stl | 84 × 75 × 18 mm | 4 | 30% |
| jaw.stl | 81 × 19 × 16 mm | 4 | 30% |

## Build the base

The turning servo and the ESP32 board go in here.

### 1. Snap the first servo into the base

<img src="images/step-01.png" width="560" alt="A servo being lowered, shaft up, into the ring in the middle of the base">

1. Set the base down with the USB notch in its wall on your left.
2. Stand a servo between the two rails, **shaft up**, with the shaft over the middle of the ring.
3. Press down until both posts click over the servo’s ears.
4. Lead its cable out through the nearest gap in the ring, toward the right side.

### 2. Solder five wires to the ESP32 board

1. Take five female jumper wires, 20 cm long and each a different color. Cut the plug off one end of each, and leave the other plug on.
2. Solder the bare ends to the ESP32 board: **5V, G, 3V, 5 and 6**. Go by the labels printed on your board.
3. Label the loose ends as you go.

| Wire | ESP32 board | Servo board |
|---|---|---|
| Red | 5V | V+ |
| Black | G (GND) | GND |
| White | 3V (3.3 V) | VCC |
| Green | 5 | SDA |
| Yellow | 6 | SCL |

Check with a meter that 5V and G aren't touching. **VCC and V+ are different pins.** VCC gets 3.3 V from the ESP32 board. V+ is the servos' 5 V.

### 3. Click the ESP32 board into the base

<img src="images/step-03.png" width="560" alt="The ESP32 board above its pillars in the base, with five wires running to the back">

1. Point the USB-C socket at the notch in the left wall.
2. Keep the wires under the board, clear of its edges. Lead them round the ring to the back.
3. Press the board down onto its two pillars until the side posts click over it.

### 4. Connect the servo board

<img src="images/wiring.png" width="760" alt="Wiring. The ESP32 board joins the servo board at 5V to V+, G to GND, 3V to VCC, 5 to SDA and 6 to SCL. The 5 volt supply goes to the green screw terminal. Turn, lift, elbow and jaw plug into channels 0 to 3.">

Do this on the table, next to the base.

1. Push the five plugs onto the pins at one end of the servo board, as the table in step 2 shows. OE stays empty.
2. With the 5 V supply unplugged from the wall, screw its two wires into the green terminal: plus to V+, minus to GND.
3. Before you power it, check plus and minus with a meter. The wrong way round can ruin both boards.

**Use one supply at a time.** Before you connect USB to a computer, unplug the 5 V supply and pull the red wire off V+. Otherwise the servos try to run from the computer.

### 5. Center all four servos

1. [Load the program](#load-the-program). Then unplug USB and put the red wire back on V+.
2. Plug the servos into the servo board: **turn in 0, lift in 1, elbow in 2, jaw in 3**. The brown wire goes to the row marked GND, at the edge of the board.
3. Lay the three loose servos where they can't roll.
4. Plug in the 5 V supply. The program turns every servo to 90° as it starts, one after another.
5. Wait until they stop, then unplug the supply.
6. Unplug all four servos, and mark the loose ones lift, elbow and jaw. Pull the five wires off the servo board too.

**Don't turn a servo's shaft by hand until its horn is on.** Every horn goes on at this middle position.

## Add the turret and servo board

The lid closes around the turret in two halves, so nothing has to be threaded through a hole.

### 6. Set the turret on its ring

<img src="images/step-06.png" width="560" alt="The turret above the base, about to sit on the ring around the first servo">

1. Lower the turret onto the ring around the first servo, **wide flange down**.
2. Check that it turns freely.

It's only resting there for now. The horn holds it next, and the lid traps its flange.

### 7. Join the turret to the first servo

<img src="images/step-07.png" width="560" alt="A horn being lowered between the turret’s cheeks">

1. Keep the USB notch on your left. Turn the turret so the cheeks’ **sloped side faces right**, as shown.
2. Drop a horn between the cheeks with its **hub facing down**.
3. Press it onto the shaft and into its pocket, on the nearest tooth, until the bumps click over its arms.
4. Fit the small screw from the servo’s bag. Snug is enough, because the gears are plastic.

Do the screw now. The next servo covers it.

### 8. Close the lid around the wires

<img src="images/step-08.png" width="560" alt="The left half of the lid above the base, seen from behind, with the right half already on and the wires coming out at the back">

1. Lower the **right half** of the lid, the one without the window, beside the turret. Press over its three tongues until each one clicks.
2. Bring the five wires and the turning servo's cable up together at the back, and lay them in the notch in the right half.
3. Fold the slack down inside, clear of the ring.
4. Lower the **left half**, with its window over the screen. Check that no wire is under its edge.
5. Press over its three tongues until each one clicks.

### 9. Stick the servo board to the back wall

<img src="images/step-09.png" width="560" alt="The servo board behind the base, about to be pressed onto the back wall">

1. Put foam tape about 3 mm thick on the back of the servo board. It has to be thicker than the solder points that stick out there.
2. Press the board onto the middle of the back wall, with the **green terminal at the top** and the servo pins facing out.
3. Plug the five wires back in, and the turning servo into channel 0.

The wall is plastic, so nothing shorts there. Keep metal away from the bare pins.

**To get back in later,** unplug the supply and take the servo board off the wall first, because it covers the back tongues. Push the left half's three tongues in through the slots in the wall with a small screwdriver, and lift. The right half comes off the same way, with the arm swung to the left.

### 10. Snap in the shoulder servo

<img src="images/step-10.png" width="560" alt="The shoulder servo being lowered between the turret’s cheeks">

1. Take the servo marked lift. Seen from the front, its shaft points right and sits at the top.
2. Slide it down between the cheeks until the ridges click over it.
3. Lead its cable down behind the turret and plug it into channel 1. Use an extension lead if it doesn’t reach with some slack.

## Build the arm

Do these on the table. The angles matter: a servo's shaft has teeth, so use the tooth nearest to the angle shown.

### 11. Press horns into the arm and jaw

<img src="images/step-11a.png" width="250" alt="A horn above its pocket in the upper jaw"> <img src="images/step-11b.png" width="250" alt="A horn above its pocket in the upper arm"> <img src="images/step-11c.png" width="250" alt="A horn above its pocket on the flat side of the forearm">

1. Start with the **jaw**. Press a horn into its pocket until the bumps click over the arms.
2. Do the same with the upper arm.
3. Turn the forearm over. Its pocket is on the **flat side**, away from the raised rim.
4. Check that every hub points into the part, toward the servo it will meet.

If a horn doesn’t fit, change the horn’s size in the design before you print anything else.

### 12. Tilt the jaw servo into the forearm

<img src="images/step-12a.png" width="375" alt="The jaw servo tilted, cable end first, going into the forearm"> <img src="images/step-12b.png" width="375" alt="The jaw servo seated level in the forearm">

1. Lay the forearm down with its raised rim facing up. Take the servo marked jaw.
2. Feed the plug and cable through the hole first.
3. Tilt the servo about 15° so its **cable end goes in first**.
4. Once the bottom of the case is through, bring it level.
5. Press one ear until its clip clicks, then the other.

To take a servo out, ease each clip outward with a small flat screwdriver.

### 13. Fit the upper jaw

<img src="images/step-13a.png" width="375" alt="The upper jaw above the jaw servo’s shaft"> <img src="images/step-13b.png" width="375" alt="The upper jaw 28 degrees open">

1. Hold the upper jaw over the lower one, with the horn’s hub facing the servo.
2. Open it **28°**, about halfway. The line through the jaw’s pivot shows the angle.
3. Press it onto the shaft at the nearest tooth.
4. Fit the small screw.

### 14. Tilt the elbow servo into the upper arm

<img src="images/step-14a.png" width="375" alt="The elbow servo tilted, cable end first, going into the upper arm"> <img src="images/step-14b.png" width="375" alt="The elbow servo seated level in the upper arm">

1. Lay the upper arm down with its horn **underneath**. Take the servo marked elbow.
2. Feed the plug and cable through first.
3. Tilt the servo about 15°, cable end first, then bring it level.
4. Press one ear until its clip clicks, then the other.

### 15. Fit the forearm to the elbow

<img src="images/step-15a.png" width="375" alt="The forearm above the elbow servo’s shaft"> <img src="images/step-15b.png" width="375" alt="The forearm bent 60 degrees down, seen from the side">

1. Do this on the table, before the arm goes on the shoulder.
2. Bend the forearm **60° down** from a straight arm. The dashed line runs from the elbow to the jaw’s pivot.
3. Press it onto the elbow shaft at the nearest tooth and fit the small screw.
4. Check that the horn’s hub went fully onto the shaft.

## Put it together

Leave the supply unplugged until the last step.

### 16. Fit the arm to the shoulder

<img src="images/step-16a.png" width="375" alt="The whole arm next to the shoulder servo, seen from behind"> <img src="images/step-16b.png" width="375" alt="The upper arm 45 degrees above level, seen from the side">

1. Hold the upper arm **45° above level**, with the jaws at the front.
2. Support the shoulder servo from the other side while you press the arm onto its shaft, on the nearest tooth.
3. Fit the small screw.

### 17. Tie the cables along the arm

<img src="images/step-17.png" width="560" alt="The finished arm from behind. Cables run down the arm to the servo board on the back wall">

1. Tie the jaw servo's cable at the slot in the forearm.
2. Leave a loose loop at the elbow, then tie both cables at the slot in the upper arm.
3. Leave another loose loop at the shoulder. Plug the elbow into channel 2 and the jaw into channel 3, with extension leads where they're short.
4. With the supply unplugged, move each joint gently and slowly to its ends. Turn the arm all the way both ways too.

Nothing should pull tight or catch. If a joint feels stiff, don't force it.

## First run

### 18. Power it up slowly

<img src="images/step-18.png" width="560" alt="The finished arm reaching down in front of its base">

1. Clear the desk around the arm. Keep fingers away from the jaws and the elbow.
2. Move the arm gently close to the pose in step 16, so it doesn’t jump far.
3. Plug in the 5 V supply. The servos wake one at a time and go to that pose.
4. On your phone, join the Wi-Fi network `ROBOT-ARM`. The password is on the arm’s screen.
5. Open `http://192.168.4.1` and move one slider a little at a time. Check it against [the list below](#what-each-slider-does).
6. When all four are right, press **Say hello** to see it wave.

If a joint strains or turns the wrong way, unplug the supply. Don’t keep trying it.

### What each slider does

As you raise the slider:

| Slider | What should happen |
|---|---|
| Turn | The arm swings counterclockwise, seen from above |
| Lift | The upper arm rises |
| Elbow | The arm straightens |
| Jaw | The jaws open |

### The buttons

| Button | What it does |
|---|---|
| Stop | Stops where it is and holds |
| Center | Goes back to the pose in step 16 |
| Relax servos | Lets go. The arm will drop, so support it |
| Save pose | Remembers this pose, up to 20 |
| Play poses | Repeats the saved poses until you press Stop |
| Say hello | Waves |
| Fetch | Moves a cork from one side to a saucer on the other |

**To set up Fetch:** lay a cork about 24 mm thick on its side, on the side away from the USB socket, 40° from straight ahead and 113 mm out from the turning axis. Put a low saucer at the matching spot on the other side.

The arm can't come straight down on things. Lower it beside them with the jaws open, then turn in from the side. Lift light things only: about 20 g at full stretch and 30 g closer in. Those figures are estimates.

### What the screen shows

| Screen | Meaning |
|---|---|
| Wi-Fi name and password | Ready, with no phone connected |
| A big number | That servo is moving, at this angle |
| Four numbers | Every joint's angle, with the moving ones highlighted |
| "limit" | It stopped to stay clear of the desk or base |
| "NO SERVO BOARD" | The servo board didn't answer. Check the white, black, green and yellow wires |

The screen shows where each servo was told to go. SG90s can't report where they really are.

## If something's off

| What you see | What to do |
|---|---|
| A joint moves the wrong way | Press **Center** first. Then open **Setup** on the phone page and tick **Reverse** for that joint. |
| A joint, or all of them, sits a few degrees off | Open **Setup** and change the trim. It goes up to 20° each way. Servo boards keep slightly different time, so a small shift in every joint is normal. |
| A joint is further off than that | Unplug the supply, take out the horn's screw, and move the horn over by a tooth or more. |
| The screen works but no servo moves | Check the supply, the two screws in the green terminal and the red wire on V+. |
| The board restarts when it moves | The supply is too weak. Use one rated 5 V, 3 A. |
| A servo buzzes at the end of its travel | Unplug it. Check that nothing is catching, then lower that joint's limit in the program. |
| The jaw buzzes on an object | Open it a little. It's squeezing harder than it needs to. |
| The arm hits the desk or base | The horns are probably on at the wrong angle. Unplug it and check steps 7, 15 and 16. |

## Load the program

1. Unplug the 5 V supply, and pull the red wire off V+ on the servo board.
2. Connect the ESP32 board to the computer by USB-C.
3. Install [PlatformIO](https://platformio.org/install/cli). Then, in the `firmware` folder:

```bash
pio run -t upload
```

4. Check that the screen shows `ROBOT-ARM` and a password. If it says NO SERVO BOARD, check the small wires.
5. Unplug USB. Put the red wire back on V+.

If the computer can't find the board, hold its B button, press R, then let go of B and try again. On the 01Space board those two buttons are underneath, so take the board out of the base first.

## Without the servo board

This is the simpler shopping list, and more soldering. All the servo power goes through the ESP32 board's 5V pin and its small diode, so keep loads very light and stop if the board gets hot.

<img src="images/strip-a.png" width="375" alt="The strip from above: four headers and a capacitor on a piece of perfboard"> <img src="images/strip-b.png" width="375" alt="The strip from below, showing which pins are joined">

You need four 3-pin male headers, a scrap of perfboard about 25 × 15 mm, a 1000 µF 10 V capacitor, six wires and a USB-C charger rated 5 V, 2 A or more. Leave out the servo board and its supply.

1. Push the four headers into the perfboard, side by side. Join the four middle pins for 5 V, and the four pins on one outer side for ground. Leave the other four separate for the signals.
2. Solder the capacitor across 5 V and ground, with its striped leg to ground. **Backwards, it can burst.**
3. Solder six wires from the ESP32 board to the strip:

| Wire | ESP32 board | Strip |
|---|---|---|
| Red | 5V | Middle pins |
| Black | G (GND) | Ground pins |
| Yellow | 3 | Turn signal |
| Green | 4 | Lift signal |
| White | 1 | Elbow signal |
| Blue | 10 | Jaw signal |

<img src="images/strip-wiring.png" width="560" alt="The board on the left, the strip in the middle and four servos on the right">

4. Tape the strip to the floor of the base, on the right, with its pins up. Plug in three extension leads for the lift, elbow and jaw, and lay them in the notch in the lid when you close it in step 8.
5. With the servos unplugged from the strip, load this version of the program:

```bash
pio run -e direct -t upload
```

6. Power it from the charger, not from a computer.
