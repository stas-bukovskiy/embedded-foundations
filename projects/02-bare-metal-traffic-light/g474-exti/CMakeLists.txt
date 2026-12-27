cmake_minimum_required(VERSION 3.22)
project(traffic C ASM)  
 
set(CMAKE_C_STANDARD 11)

set(CPU_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)                       # one list, used for compile AND link

add_executable(traffic.elf  Core/Src/main.c Core/Src/stm32g4xx_hal_msp.c Core/Src/stm32g4xx_it.c Core/Src/syscalls.c Core/Src/sysmem.c Core/Src/system_stm32g4xx.c Core/Startup/startup_stm32g474cbtx.s Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_adc.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_adc_ex.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_cortex.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_dma.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_dma_ex.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_exti.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash_ex.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash_ramfunc.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_gpio.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_pwr.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_pwr_ex.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_rcc.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_rcc_ex.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_tim.c Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_tim_ex.c)
target_include_directories(traffic.elf PRIVATE Core/Inc Drivers/STM32G4xx_HAL_Driver/Inc …/Inc/Legacy Drivers/CMSIS/Device/ST/STM32G4xx/Include Drivers/CMSIS/Include)
target_compile_definitions(traffic.elf PRIVATE DEBUG  USE_HAL_DRIVER  STM32G474xx)
target_compile_options(traffic.elf PRIVATE ${CPU_FLAGS} -O0 -g3 -Wall -ffunction-sections -fdata-sections)
target_link_options(traffic.elf PRIVATE ${CPU_FLAGS} -T${CMAKE_SOURCE_DIR}/STM32G474CBTX_FLASH.ld --specs=nosys.specs --specs=nano.specs -Wl,-Map=traffic.map -Wl,--gc-sections)

add_custom_command(TARGET traffic.elf POST_BUILD        # after linking: size + .bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:traffic.elf>
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:traffic.elf> traffic.bin)
    
    