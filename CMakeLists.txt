cmake_minimum_required(VERSION 3.10)
project(SIMSecure)

set(CMAKE_TOOLCHAIN_FILE toolchain.cmake) # Assume toolchain for ARM

add_executable(simsecure.elf
    src/main.c
    src/uart/uart.c
    src/at/at_handler.c
    src/sms/sms_parser.c
    src/storage/eeprom_24lc256.c
    src/auth/otp.c
    src/whitelist/whitelist.c
    src/exec/command_exec.c
    src/firewall/firewall.c
    src/crypto/aes_wrapper.c
    src/platform/stm32/stm32_hal_wrappers.c
)

target_include_directories(simsecure.elf PRIVATE src include)
target_link_libraries(simsecure.elf stm32f1xx_hal) # Assume HAL lib

set_target_properties(simsecure.elf PROPERTIES
    COMPILE_FLAGS "-mcpu=cortex-m3 -mthumb -Wall"
    LINK_FLAGS "-T board/stm32f103/linker.ld"
)