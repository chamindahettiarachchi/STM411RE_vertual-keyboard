cmake_minimum_required(VERSION 3.22)

# ------------------------------------------------------
# Project configuration
# ------------------------------------------------------
set(CMAKE_PROJECT_NAME vs_Blinky)

# Bare-metal firmware (not Windows executable)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_EXECUTABLE_SUFFIX ".elf")

project(${CMAKE_PROJECT_NAME} C ASM)

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# ------------------------------------------------------
# Language standards
# ------------------------------------------------------
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# Export compile_commands.json (VS Code, clangd)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ------------------------------------------------------
# Create firmware target
# ------------------------------------------------------
add_executable(${CMAKE_PROJECT_NAME})

# ------------------------------------------------------
# Add STM32CubeMX generated code
# Cube will automatically add:
#  - MCU flags (mcpu, fpu, float-abi)
#  - Linker script
#  - HAL / CMSIS includes
# ------------------------------------------------------
add_subdirectory(cmake/stm32cubemx)

target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
)

# ------------------------------------------------------
# Remove host system libraries (important on Windows)
# ------------------------------------------------------
set(CMAKE_C_STANDARD_LIBRARIES "")
set(CMAKE_CXX_STANDARD_LIBRARIES "")
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)



