# STM32F103 EEPROM Emulation in Internal Flash

An Embedded C portfolio project by **Hamed Rahimi**. A 16×2 LCD shows a counter, and a dedicated SAVE button commits the count to the last 1 KiB of internal Flash on an STM32F103C8T6. The Proteus recording shows which changes survive a simulated reset.

## Explore the firmware

| Engineering question | Source |
| --- | --- |
| What happens when SAVE is pressed or the MCU resets? | [Application logic](Firmware/Core/Src/main.c) |
| How does the linker keep code out of the storage page? | [STM32F103C8 linker script](Firmware/STM32F103C8TX_FLASH.ld) |
| Which page and RAM mirror size does this project use? | [EEPROM configuration](Firmware/eeprom/eeConfig.h) |
| How are staged bytes written to Flash? | [EEPROM driver](Firmware/eeprom/ee.c) |

## Download and run the demo

[Download the complete STM32CubeIDE project and Proteus demo](stm32-eeprom-emulation-v1.0.0.zip) · [Watch the captioned simulation](stm32-eeprom-demo.mp4)

1. Extract the project ZIP into a folder.
2. Open `STM32F103_EEPROM_Emulation.pdsprj` in Proteus. Set the MCU **Program File** to the supplied `EEPROM_LCD.hex` in the same folder and start the simulation.
3. Set the counter to 5, press SAVE, then reset. Change the counter again without saving and reset a second time. Compare both results with the video.
4. To inspect or build the application, import the extracted `Firmware/` directory as an existing STM32CubeIDE project. The HEX is the original supplied image. The published Proteus copy uses a relative firmware path and cleared workstation metadata. It has not been independently run in Proteus.

![Proteus schematic with STM32F103, character LCD and controls](proteus-schematic.png)

[Watch the 36-second demo](stm32-eeprom-demo.mp4) · [English subtitles](stm32-eeprom-demo.en.srt)

## What the simulation shows

| Action | Result after simulated reset |
| --- | --- |
| Change the counter before the first save | Counter returns to 0 |
| Set the counter to 5 and press SAVE | Counter returns to 5 |
| Change the counter again without saving | Counter returns to the last saved value, 5 |

## Firmware design

```mermaid
flowchart TD
    Buttons["UP and DOWN buttons"] --> Counter["Counter in RAM"]
    Counter --> LCD["16×2 LCD"]
    Save["SAVE button"] --> Record["Counter byte and bitwise complement"]
    Counter --> Record
    Record --> Commit["Stage in RAM and commit"]
    Commit --> Page["Reserved Flash page 63"]
    Page --> Boot["Read and check the record on startup"]
    Boot --> Counter
```

| Region | Address range | Size |
| --- | --- | --- |
| Application Flash | 0x08000000–0x0800FBFF | 63 KiB |
| Reserved Flash page 63 | 0x0800FC00–0x0800FFFF | 1 KiB |
| Counter record | 0x0800FC78–0x0800FC79 | 2 bytes |

The linker leaves the last page available for storage. SAVE stages the counter and its bitwise complement at offset 120 via `ee_writeToRam()` and then calls `ee_commit()`. On startup, the application calls `ee_init()` and `ee_read()`, and accepts the record if both bytes XOR to `0xFF`.

| Signal | Connection |
| --- | --- |
| UP / DOWN / SAVE | PB0 / PB1 / PB2 (active low) |
| LCD RS / E | PA0 / PA1 |
| LCD D4–D7 | PA2–PA5 |
| LCD R/W | GND |

## Validation scope

The results above come from the supplied Proteus recording. Each commit erases and rewrites the reserved page. Wear leveling, recovery from interrupted writes, physical power-cycle behavior and Flash endurance are outside the demonstrated scope.

## Credits

Hamed Rahimi integrated the firmware and prepared the LCD counter and Proteus demonstration. The EEPROM emulation driver is adapted from [Nima Askari’s STM32 EEPROM library](https://github.com/nimaltd/ee/tree/98126ce83bdcf0e65411d0930b64ef5981a24627).

## License

The combined firmware is distributed under [GNU GPL version 3](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md) for the historical EEPROM driver attribution and bundled vendor licenses.
