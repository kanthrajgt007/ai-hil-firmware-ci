*** Settings ***
Suite Setup       Setup
Suite Teardown    Teardown
Test Setup        Reset Emulation
Resource          ${RENODEKEYWORDS}

*** Test Cases ***
Should Load Emulated STM32F4 Platform
    Execute Command          mach create
    Execute Command          machine LoadPlatformDescription @platforms/cpus/stm32f4.repl
    ${peripherals}=          Execute Command    peripherals
    Should Contain           ${peripherals}     usart2
    # Once cross-compiled with arm-none-eabi-gcc, load the ELF & UART tester before Start Emulation:
    # Execute Command        sysbus LoadELF @${CURDIR}/../firmware/stm32_target.elf
    # Create Terminal Tester sysbus.usart2
    Start Emulation
    # Write Line To Uart     PING
    # Wait For Line On Uart  PONG
