# NHK Board by NightHawk Robotics - Arduino board package

Adds **Tools > Board > NHK Board > Vitas32** to the Arduino IDE, installed from
Boards Manager. It ships the `vitas32` library and examples, so nothing else needs installing.

Vitas32 = ESP32-S3 N8R8 with these defaults (all still changeable in the Tools menu):

| Setting          | Default                           |
|------------------|-----------------------------------|
| Flash Size       | 8MB                               |
| PSRAM            | OPI PSRAM                         |
| USB Mode         | Hardware CDC and JTAG             |
| USB CDC On Boot  | Enabled (Serial over USB)         |
| Partition Scheme | 8M with spiffs (3MB APP/1.5MB SPIFFS) |
| Boot Splash      | Enabled (1.5 s): shows "Vitas32" on the OLED at every power on / reset |

Board define: `ARDUINO_VITAS32`. `Wire.begin()` defaults to the OLED pins (SDA 10, SCL 21).
There is no `LED_BUILTIN`: GPIO 48 is servo 5.

Boot splash: on every power on, RESET or `ESP.restart()` the board shows "Vitas32" on the OLED,
then clears the screen and starts the sketch. This works with any sketch (even without the
vitas32 library). Tools > Boot Splash: Enabled (1.5 s) / Short (0.5 s) / Disabled (clear screen only).
The screen is cleared at every boot in all three modes. Skipped after deep sleep wake-up and when
no OLED is connected (code: `nhk/esp32/variants/vitas32/variant.cpp`).

## Prerequisite
Boards Manager does **not** install it for you: first install **esp32 by Espressif Systems 3.3.10**
(Tools > Board > Boards Manager > search "esp32"). This package borrows its compiler, core and upload tools.

## Install in Arduino IDE
1. File > Preferences > **Additional boards manager URLs**, add:

   ```
   https://raw.githubusercontent.com/Karibura-Cyber/nhk-arduino-board/main/dist/package_nhk_index.json
   ```
2. Tools > Board > Boards Manager > search **NHK Board** > Install.
3. Tools > Board > NHK Board > **Vitas32**. Examples: File > Examples > vitas32.

## Releasing a new version
1. Edit `nhk/esp32/platform.txt` `version=` (e.g. 1.0.1). Library changes go in `../vitas32/` if you have
   that folder next to this repo (build.ps1 copies it in), otherwise edit `nhk/esp32/libraries/vitas32/`.
2. Run `powershell -ExecutionPolicy Bypass -File build.ps1`. It writes `dist/nhk-esp32-<version>.zip` and
   rewrites `dist/package_nhk_index.json` with the new SHA-256 and size.
3. Commit and push. Boards Manager offers the update (GitHub raw links can take a few minutes to refresh).

Old zips can stay in `dist/`, but the index lists only the current version.

Local test without pushing: `build.ps1 -BaseUrl http://localhost:8000`, run `serve.ps1`, and use
`http://localhost:8000/package_nhk_index.json` as the URL. Run `build.ps1` again before committing.

## Layout
```
nhk/esp32/
  platform.txt        name, version, and esp32 tool paths (see note inside)
  boards.txt          Vitas32 (copy of esp32 3.3.10 "ESP32S3 Dev Module" with Vitas32 defaults first)
  variants/vitas32/   pins_arduino.h
  libraries/vitas32/  bundled library (copied by build.ps1)
build.ps1  serve.ps1  dist/
```
