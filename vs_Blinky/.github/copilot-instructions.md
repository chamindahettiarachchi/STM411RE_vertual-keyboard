# Copilot instructions for vs_Blinky

Short, actionable guidance for AI contributors working on this STM32CubeMX C project.

- **Project type:** STM32F411 (HAL) generated project; CubeMX output integrated with CMake.
- **Top-level build:** CMake with presets in `CMakePresets.json` (Ninja generator).
- **Toolchain file:** `cmake/gcc-arm-none-eabi.cmake` — expects `arm-none-eabi-*` tools on PATH.
- **Linker script / startup:** `STM32F411XX_FLASH.ld`, `startup_stm32f411xe.s` are required for linking.

Key places to read first
- `cmake/stm32cubemx/CMakeLists.txt` — shows how CubeMX sources and HAL drivers are added.
- `Core/Src/main.c` — canonical example of generated code and the `/* USER CODE BEGIN */...END` blocks.
- `Drivers/STM32F4xx_HAL_Driver` — HAL sources and headers; changes here are sensitive.

Important conventions and patterns
- Treat generated code as owned by CubeMX. Only modify inside `USER CODE BEGIN/END` regions in files like
  `Core/Src/main.c`, `Core/Inc/*` and `cmake/stm32cubemx/*` sources. Avoid editing generated CMake lists; update via CubeMX when possible.
- CMake integration: `cmake/stm32cubemx` creates an `stm32cubemx` INTERFACE and an object library `STM32_Drivers`.
  New application code should be added under `Core/Src`/`Core/Inc` and included via top-level CMake when needed.
- Compiler/linker flags and MCU specifics live in `cmake/gcc-arm-none-eabi.cmake` (C flags, FPU, linker flags, map file).

Build / test / debug notes (concrete commands)
- Configure (Debug):
  `cmake --preset Debug`
- Build:
  `cmake --build --preset Debug`  (creates `${sourceDir}/build/Debug` by preset)
- Requirements: `cmake` >= 3.22, `ninja`, and GNU ARM toolchain (`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, `arm-none-eabi-size`).

Patterns to follow when editing
- Keep user changes localized to `USER CODE` blocks. If you need to add new peripheral init code, prefer adding a new `MX_<PERIPH>_Init()` in `Core/Src` and call it from `main` inside a user block.
- Use existing HAL APIs (see `Drivers/STM32F4xx_HAL_Driver/Inc/*`) rather than re-implementing low-level routines.

Integration points & cross-component communication
- Startup / system init: `startup_stm32f411xe.s` + `system_stm32f4xx.c` set clock and vector table.
- Peripherals: initializers live in `Core/Src` and use HAL handles (e.g. `UART_HandleTypeDef huart2` in `main.c`).

What not to do
- Do not remove or rename linker/startup files. Do not edit CubeMX-generated CMake lists outside of the designated places.

If unsure, ask the user which part to modify (CubeMX vs application code). Provide proposed diffs that only touch `USER CODE` regions when possible.

Feedback request: please tell me any missing workflows or files you'd like highlighted (flash commands, CI, or debugging scripts).
