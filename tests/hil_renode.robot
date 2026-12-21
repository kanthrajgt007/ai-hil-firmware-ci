*** Settings ***
Suite Setup       Setup
Suite Teardown    Teardown
Test Setup        Reset Emulation

*** Test Cases ***
Should Boot Emulated UART And Respond
    Execute Command          mach create
    Execute Command          machine LoadPlatformDescription @platforms/cpus/stm32f4.repl
    Create Terminal Tester   sysbus.usart2
    Start Emulation
    # Load your ARM ELF here when cross-compiled with arm-none-eabi-gcc:
    # sysbus LoadELF @${CURDIR}/../firmware/stm32_target.elf
    Write Line To Uart       PING
    Wait For Line On Uart    PONG
