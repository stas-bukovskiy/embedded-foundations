set(CMAKE_SYSTEM_NAME      Generic)          # no OS on the target ("bare metal")
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_C_COMPILER   arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY      arm-none-eabi-objcopy)
set(CMAKE_SIZE         arm-none-eabi-size)
# CMake test-compiles a tiny program at configure time. Linking it would fail
# (no linker script) → tell CMake to only build a library for the test.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)