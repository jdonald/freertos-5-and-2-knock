# freertos-5-and-2-knock

A FreeRTOS firmware for the Arduino Uno R3 that blinks the built-in LED in the
rhythm of **"Shave and a Haircut, Two Bits"** every time the board resets.

Press the **Reset** button on your Uno and watch the LED (pin 13) tap out the
classic 7-note knock pattern, then stay off until the next reset.

## Hardware Requirements

- **Arduino Uno R3** (or compatible ATmega328P board)
- **USB cable** (Type-A to Type-B) to connect the board to your computer

## Software Prerequisites

Install [PlatformIO](https://platformio.org/) — it handles the AVR toolchain,
library dependencies, and flashing automatically on all platforms.

### Option A: PlatformIO CLI (recommended)

Install via pip (requires Python 3.6+):

```bash
pip install platformio
```

Or use the installer script:

```bash
# Linux / macOS
curl -fsSL -o get-platformio.py https://raw.githubusercontent.com/platformio/platformio-core-installer/master/get-platformio.py
python3 get-platformio.py
```

On **Windows**, you can also install via the
[PlatformIO Core installer](https://docs.platformio.org/en/latest/core/installation/methods/installer-script.html).

### Option B: VS Code Extension

Install the
[PlatformIO IDE extension](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide)
from the VS Code marketplace. It bundles PlatformIO Core automatically.

## Building

Compile the firmware:

```bash
pio run
```

PlatformIO will automatically download the AVR toolchain and the
[FreeRTOS library](https://registry.platformio.org/libraries/feilipu/FreeRTOS)
on the first build.

## Flashing to the Arduino

Connect the Uno via USB and run:

```bash
pio run --target upload
```

PlatformIO auto-detects the serial port in most cases. If it fails to find
the board, specify the port manually:

| Platform | Typical Port | Command |
|----------|-------------|---------|
| Linux | `/dev/ttyACM0` | `pio run --target upload --upload-port /dev/ttyACM0` |
| macOS | `/dev/cu.usbmodem*` | `pio run --target upload --upload-port /dev/cu.usbmodem1401` |
| Windows | `COM3` | `pio run --target upload --upload-port COM3` |

## Usage

After flashing, the LED will immediately play the pattern once. To replay it,
press the **Reset** button on the Arduino board. Each reset restarts the
firmware and plays the full "Shave and a Haircut, Two Bits" rhythm.

## Project Structure

```
freertos-5-and-2-knock/
├── platformio.ini    # PlatformIO build configuration
├── src/
│   └── main.cpp      # FreeRTOS firmware (blink task + rhythm data)
├── .gitignore
├── LICENSE           # MIT
└── README.md
```

## Rhythm Reference

The LED blinks the following 7-note pattern (tempo ~100 BPM):

```
 "Shave  and  a   hair -- cut   ···   two   bits"
    *     * *   *      *           *      *
```

| Note | Lyric | Duration | LED ON | LED OFF |
|------|-------|----------|--------|---------|
| 1 | Shave | Quarter | 270 ms | 30 ms |
| 2 | and | Eighth | 120 ms | 30 ms |
| 3 | a | Eighth | 120 ms | 30 ms |
| 4 | hair | Quarter | 270 ms | 30 ms |
| 5 | cut | Dotted quarter | 420 ms | 300 ms (phrase rest) |
| 6 | two | Quarter | 270 ms | 30 ms |
| 7 | bits | Dotted quarter | 450 ms | — |

Total pattern duration: ~2.4 seconds.

## Troubleshooting

**"No device found" / upload fails**
- Make sure the USB cable supports data (not charge-only).
- Check that the board appears as a serial port (`ls /dev/tty*` on Linux/macOS,
  Device Manager on Windows).
- Some Uno clones use a CH340 USB-serial chip that requires a
  [separate driver](http://www.wch-ic.com/downloads/CH341SER_ZIP.html) on
  Windows and older macOS versions.

**Permission denied on `/dev/ttyACM0` (Linux)**
- Add your user to the `dialout` group: `sudo usermod -aG dialout $USER`
- Log out and back in for the change to take effect.

**Build errors about missing toolchain**
- Run `pio run` again — PlatformIO may need to retry downloading packages.
- Ensure you have an internet connection on the first build.

## License

[MIT](LICENSE)
