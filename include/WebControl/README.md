# WebControl: control from a phone or laptop
**What it is:** the board makes its own Wi-Fi network and shows a web page with buttons, calibration and a drawing of the robot.
**Open it when:** you want to change the page or how it connects.

## How to use it
1. Upload, then power the board.
2. On your phone, join Wi-Fi **SpiderRobot**, password **spider1234**. If told there is no internet, stay connected.
3. In a browser type `http://192.168.4.1`.

In code (already in `src/main.cpp`):

    WebControl web(robot);
    web.begin();    // in setup()
    web.update();   // in loop()

## Add a button
Open `WebPage.h`, find the line starting `fill('acts'` and add your command word to the list, for example `'nod'`. The word must be one RobotController understands. Save and upload.

## Tabs
Drive, Tricks, Record, Tune and Calibrate. The page asks the board for its state four times a second and shows the angles, the calibration values and the tuning values.

## What you can safely change
Network name and password in `../WifiSettings.h`. Colours in the `<style>` part of WebPage.h.

## Methods
| Method | Inputs | What it does |
|---|---|---|
| begin | none | starts Wi-Fi and the page |
| update | none | answers the page; stops a walk after 3 s of silence |
| runCommand (internal) | word from the page | runs it |
| sendState (internal) | none | sends angles, calibration and tuning to the page |
| sendSequence (internal) | none | sends the recorded frames to the page |

**Used by:** src/main.cpp.
