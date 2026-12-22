# 4 Legged Robot: start here

You type a word such as `wave` on your computer, it travels down the USB cable to the ESP8266 board, and the board moves the servos (the small motors).

**Status:** the author has built, uploaded and run this on a real robot: the web page, calibration and walking work. Sidestepping is experimental. The tricks are starting points you can tune.

## See it move
![The spider robot walking and turning on a tiled floor](docs/images/demo.gif)

<!-- Walkthrough video: on GitHub, edit this file and drag the video onto the empty line below. -->
https://github.com/user-attachments/assets/11385376-bf51-432b-b72c-8d8cdbbd4e76

## What you need
- An ESP8266 board (a NodeMCU v2 sitting on a breakout board is assumed)
- Eight MG90S servos (the 180 degree type)
- A frame where each leg has a **hip servo** on the body carrying **link 1**, with a **lift servo** at the end of link 1 that swings **link 2** (the foot)
- A separate 5 V power supply for the servos, at least 4 A, and a capacitor of 1000 uF or more across it
- A USB data cable (some cables only charge)
- A computer with VS Code and the PlatformIO extension (step 0 shows how to get them)

## License
Free to use, change and share under the MIT license (see the LICENSE file).

## Words used here
- **Upload:** copy the program from your computer onto the board.
- **Terminal:** a box where you type commands to your computer.
- **Serial Monitor:** a terminal that talks to the board.
- **Calibrate:** teach the code where "zero" is for each leg.
- **Servo:** a small motor that turns to an angle you ask for.
- **Link:** a rigid arm of a leg.
- **Tune:** adjust how the robot moves, such as step length.
- **Frame:** one pose in a movement you record. The robot glides from frame to frame.

## Which file do I open?
| I want to | Open |
|---|---|
| change pins, limits or the starting values of the movement settings | include/Config.h |
| change step length, height or speed while it runs | the **Tune** tab on the control page (step 9) |
| invent a new movement | the **Record** tab on the control page (step 10) |
| add a new trick | include/Actions/README.md |
| change the words I type | include/RobotController/README.md |
| understand how the parts connect | docs/ARCHITECTURE.md |

## Step 0: get the tools and the code
1. Install **VS Code** from code.visualstudio.com.
2. Open VS Code, click the **Extensions** icon (four squares on the left), search for **PlatformIO IDE**, press **Install**, and wait a few minutes until it says it is finished. Restart VS Code if it asks.
3. Get the code: on the GitHub page press the green **Code** button, then **Download ZIP**, and unzip it. Or, if you use Git, run `git clone` with the repository address.
4. Plug the board into the computer. On Windows, open **Device Manager** and look under **Ports**: a new COM port should appear. If not, install the driver for the USB chip printed near the board's USB socket (often CP2102 or CH340): search for its name plus "driver".

*Worked if:* PlatformIO shows an ant-head icon on the left of VS Code, and a COM port appears when the board is plugged in.

## Step 1: open the project
In VS Code choose **File > Open Folder** and pick the project folder, the one that contains `platformio.ini`.
*Worked if:* you see `platformio.ini` in the file list on the left.

## Step 2: open the right terminal
Click the PlatformIO icon (ant head) on the far left, then **Miscellaneous > PlatformIO Core CLI**. A terminal opens at the bottom.
*Check:* type `pio --version` and press Enter. A version number should appear.

## Step 3: upload (servos not powered yet)
Plug the board into the computer with a USB data cable. In that terminal type:

    pio run -t upload

*Worked if:* it ends with `SUCCESS`. The first time takes longer because it downloads tools.
*If not:* try another cable, close any Serial Monitor, and read the first line containing `error`.

## Step 4: open the control page
You control the robot from a web page that the board serves itself, so no cable is needed once the program is uploaded.

1. Power the board (USB is fine for this).
2. On your phone or laptop open the Wi-Fi list and join **SpiderRobot**, password **spider1234**. If it says "no internet", stay connected.
3. Open a browser and type `http://192.168.4.1` in the address bar.

*Worked if:* you see the title "4 Legged Robot" with a green dot saying **Connected** and a drawing of the robot on a web-like floor.
*If not:* check you are still on the SpiderRobot network, turn mobile data off, press the board's reset button and wait ten seconds.

The page has three tabs: **Drive** (walking), **Tricks** (poses and tricks) and **Calibrate**. The red **Stop** button at the bottom is always there.

## Step 5: wire the servos (power off)
Each servo has three wires.

| Servo wire | Goes to |
|---|---|
| Orange or yellow (signal) | the pin in the table below |
| Red (power) | + of a separate 5 V supply (at least 4 A) |
| Brown (ground) | - of that supply |

Also run a wire from the supply's - to a **GND** pin on the board. Without it the servos do not understand the signals.

| Leg | Hip (swing, x-y) | Lift (up and down, z) |
|---|---|---|
| Front left | D8 | D7 |
| Front right | D4 | D2 |
| Hind left | D6 | D5 |
| Hind right | D1 | D0 |

Test with one servo first: connect it to D7, switch on, open the control page, go to **Tricks** and press **Sit**, then **Stand**. *Worked if:* it moves. Then connect the rest.

## Step 6: fit the legs
Each leg has **two servos and two links** (a link is a rigid arm).

![The two servos and two links of each leg](docs/images/joints.svg)

| Part | What it is |
|---|---|
| **Hip servo** (x-y) | Sits on the body. It swings the whole leg forward and back, flat over the ground. |
| **Link 1** | The first arm. It is fixed to the hip servo and carries the lift servo at its far end. |
| **Lift servo** (z) | Sits at the end of link 1. It swings link 2 up and down. |
| **Link 2** | The second arm, the foot (end effector). The lift servo swings it, and when it swings down it pushes the robot up. |

Each servo needs its own **zero position**, the middle of its travel. Zero is *not* the standing pose.

**Do you set the lift joints "standing"? No.** Set them to zero. Standing is something the software does later, by swinging link 2 about 25 degrees further down. If you fit the legs standing, the robot has no room to move.

1. **Prop the robot** on a box so its feet hang in the air and the body does not touch the table.
2. Switch on the servo supply, open the control page (step 4), go to the **Calibrate** tab, and press **Move all to zero**. (The robot also does this every time it powers on.) The servos now hold the middle position.
3. **Hip zero.** Seen from above, the four legs form an X. Each leg (link 1, then link 2) points out at about 45 degrees. The blue dot is the lift servo at the end of link 1:

![Hip zero: legs in an X shape](docs/images/hip-zero-top-view.svg)

4. **Lift zero.** Seen from the side, link 1 points straight out from the hip and link 2 hangs from the lift servo, angled about 30 degrees below level. The foot hangs in the air because the robot is propped up (drawing 1). The foot reaches the floor only in drawing 2, standing, which the software does later:

![Lift zero and standing positions](docs/images/lift-zero-side-view.svg)

5. Push each link on straight and screw it down. Do not twist a servo by hand while it is powered.

*Worked if:* all four legs look the same, and none moves when you let go.
*If not:* the servo shaft has teeth, so a link can only sit at certain angles. Pull it off, turn it one tooth, and push it back on. The rest is fixed in step 7.

If your link 2 cannot reach about 30 degrees below level, put it as close as you can and use the **+** and **-** buttons in step 7. The robot only needs link 2 to move down from zero when you press **Stand up** (step 7.3).

## Step 7: calibrate on the control page
Calibrating tells the robot where "straight" is for each joint and which way each servo turns. You only do it once, and everything is done on the page.

![Calibration steps](docs/images/calibration-flow.svg)

Open the **Calibrate** tab. It looks like this, and every button is explained next to it:

![The Calibrate tab](docs/images/calibrate-tab.svg)

### 7.1 Move all joints to zero
Press **Move all to zero** (you did this in step 6). *You should see:* the status line say "All joints are at zero", and the drawing show legs in an X.

### 7.2 Fine-tune each joint
Compare each real leg with the picture in step 6. If a joint is a few degrees off, press **+** or **-** on its row. Each press turns that joint by 1 degree, and the number between the buttons shows your total nudge.

1. Look at the leg, press **+**, and watch it. If it moved the wrong way, press **-** until it comes back, then keep going.
2. Stop when the leg looks like the picture. Nudges can go up to 30 degrees either way.

*If a joint needs more than 30:* pull the leg off, turn it a few teeth, and nudge again.

### 7.3 Check the directions
A servo does not know which way is "forward" on your robot. You tell it by checking two things.

![How to check lift and hip directions](docs/images/direction-checks.svg)

1. Press **Stand up**. Link 2 on every leg should swing **down**. If a foot moves up, press **Flip direction** on that leg's **Lift** row, then press **Back to zero** and **Stand up** again.
2. Press **Back to zero**, then **Swing hips forward**. Every foot should swing toward the **front** of the robot. If one swings back, press **Flip direction** on that leg's **Hip** row, then repeat.

*Worked if:* in both tests all four legs move the same way.

### 7.4 Save
Press **Save calibration**. *You should see:* the status line say "Calibration saved on the board."

This keeps your nudges and flips even after the robot is switched off. **Erase saved calibration** (press twice) forgets them if you want to start again.

## Step 8: play
Put the robot on the floor. On the **Drive** tab press **Forward**, then **Stop**. Try the turn and step buttons. On the **Tricks** tab press **Stand**, then **Wave** or **Dance**. The slider on the Drive tab changes speed. On a laptop the arrow keys walk and turn, and space stops.

If it tips over, see step 9.

## Step 9: tune the movement
Open the **Tune** tab. It has five sliders, and every slider says what it does:

| Slider | What it changes | Try this if |
|---|---|---|
| Body height | how high the body stands | it drags its belly (raise) or wobbles (lower) |
| Step length | how far each leg swings | it goes slowly (raise) or slips and tips (lower) |
| Foot lift | how high a foot rises in a step | feet catch on the floor (raise) |
| Weight shift | how far the body leans off the lifted leg | it tips over while stepping (raise) |
| Step time | how long each part of a step takes | it is jerky or tips (raise = slower and smoother) |

1. Change **one** slider, then go to the **Drive** tab and press **Forward** to watch the result. Changes apply from the next movement.
2. When you like it, return to **Tune** and press **Save settings**. They are kept after power-off.
3. **Back to defaults** returns to the starting values in `include/Config.h`.

*Worked if:* moving a slider changes how the robot walks. *If not:* check the green Connected dot at the top of the page.

For anything the sliders do not cover (pins, joint limits, the starting values), edit `include/Config.h`, save, and upload again (step 3).

## Step 10: record your own movement
The **Record** tab lets you invent a movement without writing code. A movement is a list of poses called **frames**, and the robot glides from each frame to the next.

1. Prop the robot on a box while you experiment, so a strange pose does not tip it over.
2. **Pose the robot.** Drag the sliders and the robot follows. For each leg, **Hip** swings it forward (+) or back (-), and **Lift** swings link 2 down (+) or up (-). **Start from standing** or **Start from zero** gives you a starting pose.
3. **Add frame.** Choose how long the robot takes to reach this pose (0.3 to 2 seconds) and press **Add frame**. *You should see:* the frame appear in the list under "Your frames".
4. Repeat steps 2 and 3 for each pose of your movement. You can add up to 16.
5. Press **Play once** to watch it, or **Play on loop** to repeat it. Press the red **Stop** button to end it.
6. Press **Save** to keep the movement on the board, even after power-off. **Clear all** (press twice) deletes it.

In the list, **Go to** moves the robot to that frame so you can check it, and **Delete** removes it. The first frame is also the move into the movement, so make it start from a pose that is easy to reach, such as standing.

*Worked if:* pressing Play makes the robot go through your poses in order.
*If not:* check the status line under the drawing. "Nothing recorded yet" means the list is empty.

## Optional: the Serial Monitor
You do not need it. It prints the same messages as the page and accepts the same commands, which is useful if the page does not load. Run `pio device monitor`, set line ending to LF if the tool lets you, type `help`, and press Enter. Close it before uploading.

## Problems
| What you see | What to do |
|---|---|
| `pio` is not recognised | Use the terminal from step 2 |
| The page does not open | Check you joined SpiderRobot, turn mobile data off, press reset |
| The page opens but nothing moves | Check the 5 V supply is on and its ground is joined to the board's GND |
| Board keeps restarting | The servo supply is too weak |
| A leg is far off zero | Turn it a few teeth on the shaft, then nudge |
| Board will not start | Unplug the D8 and D4 signal wires and retry |
| Robot tips over | On the Tune tab lower Step length, raise Weight shift a little, raise Step time |
| Settings are gone after a restart | Press **Save settings** (Tune), **Save calibration** (Calibrate) or **Save** (Record) |

## Project layout
| Where | What is in it |
|---|---|
| `src/main.cpp` | starts everything and reads the Serial Monitor |
| `include/Config.h` | pins, limits and starting values |
| `include/WifiSettings.h` | Wi-Fi name and password (change them if you like) |
| `include/<Class>/` | one folder per class, each with its code and a README |
| `docs/` | hardware notes, architecture and the images used in this README |

Read `docs/ARCHITECTURE.md` to see how the classes connect, and `docs/HARDWARE.md` before powering the servos.
