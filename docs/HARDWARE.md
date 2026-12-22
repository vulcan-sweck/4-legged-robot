# Hardware notes

## Power (important)
- Do NOT power the servos from the board's 3V3 or USB.
- Use a separate 5 V supply or regulator able to give at least 4 A (more is safer).
- Join the supply ground to the ESP8266 ground.
- Add a 1000 uF or larger capacitor across the servo supply.

## Pin cautions
- D8 (GPIO15) must be LOW at boot. If the board will not boot, unplug this signal and retry.
- D4 (GPIO2) must be HIGH at boot and drives the onboard LED. That servo may twitch at startup.
- D0 (GPIO16) is a special pin. Test its servo early.
- D3, RX and TX are unused.
