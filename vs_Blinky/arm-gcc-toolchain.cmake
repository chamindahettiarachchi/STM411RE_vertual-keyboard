# Tell CMake this is a bare-metal system
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# ARM GCC toolchain path
set(ARM_GCC_PATH "C:/Program Files (x86)/Arm/GNU Toolchain mingw-w64-i686-arm-none-eabi/bin")

set(CMAKE_C_COMPILER   "${ARM_GCC_PATH}/arm-none-eabi-gcc.exe")
set(CMAKE_CXX_COMPILER "${ARM_GCC_PATH}/arm-none-eabi-g++.exe")
set(CMAKE_ASM_COMPILER "${ARM_GCC_PATH}/arm-none-eabi-gcc.exe")

set(CMAKE_OBJCOPY "${ARM_GCC_PATH}/arm-none-eabi-objcopy.exe")
set(CMAKE_SIZE    "${ARM_GCC_PATH}/arm-none-eabi-size.exe")

# Do not try to run compiled executables
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
