*** Settings ***
Suite Setup       Setup
Suite Teardown    Teardown
Test Setup        Reset Emulation
Resource          ${RENODEKEYWORDS}

*** Test Cases ***
Should Boot STM32F4 Firmware And Respond Over UART
    Execute Command          mach create
    Execute Command          machine LoadPlatformDescription @platforms/cpus/stm32f4.repl
    Execute Command          sysbus LoadELF @${CURDIR}/../firmware/stm32_target.elf
    Create Terminal Tester   sysbus.usart2    defaultWaitForEcho=false
    Start Emulation
    Wait For Line On Uart    BOOT: STM32F4 Ready
    Write Line To Uart       PING    waitForEcho=false
    Wait For Line On Uart    PONG
    Write Line To Uart       READ_SENSOR    waitForEcho=false
    Wait For Line On Uart    "temp_c": 36.4
