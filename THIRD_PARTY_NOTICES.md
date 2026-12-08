# Firmware and third-party notices

Hamed Rahimi prepared the STM32F103C8T6 firmware integration, LCD counter and Proteus demonstration. His contributions to the combined firmware are distributed under GNU GPL version 3. See LICENSE. The included vendor components retain their own notices and terms.

The EEPROM driver is adapted from Nima Askari’s NimaLTD/ee. The historical comparison revision is 98126ce83bdcf0e65411d0930b64ef5981a24627, whose LICENSE is reproduced here. The supplied variant selects a single Flash programming width, reserves page 63, and uses the existing RAM mirror and commit interface. Source comments and attribution were restored for publication on 2026-12-08.

Upstream reference: https://github.com/nimaltd/ee/tree/98126ce83bdcf0e65411d0930b64ef5981a24627

STMicroelectronics and Arm copyright notices remain in the corresponding source files. Component licenses are supplied under Firmware/Drivers/CMSIS, Firmware/Drivers/CMSIS/Device/ST/STM32F1xx and Firmware/Drivers/STM32F1xx_HAL_Driver. GNU GPL version 3 applies to the combined firmware distribution. The Proteus design and video are accompanying demonstration materials.
