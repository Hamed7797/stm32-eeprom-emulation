/* EEPROM emulation by Nima Askari (NimaLTD/ee), GPL version 3.
 * STM32F103C8 integration by Hamed Rahimi. Modified distribution, 2026-12-08.
 * See LICENSE and THIRD_PARTY_NOTICES.md in the project archive. */
#ifndef __EECONFIG_H
#define __EECONFIG_H


#define   _EE_USE_FLASH_PAGE_OR_SECTOR              (63) /* Last 1 KiB page on STM32F103C8T6 */
#define   _EE_USE_RAM_BYTE                          (1024)
#define   _EE_VOLTAGE                               FLASH_VOLTAGE_RANGE_3 //  use in some devices
#endif
