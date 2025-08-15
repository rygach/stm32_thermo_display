cmake_minimum_required(VERSION 3.22)

# Настройка кросс-компиляции для STM32F103
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR cortex-m3)
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# Компиляторские флаги
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mcpu=cortex-m3 -mthumb -mfloat-abi=soft -g -Wall")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -nostartfiles -Wl,--gc-sections -Wl,-Map=${CMAKE_PROJECT_NAME}.map")

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_PROJECT_NAME Blink)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

project(${CMAKE_PROJECT_NAME})
message("Build type: ${CMAKE_BUILD_TYPE}")

enable_language(C ASM)

# Укажи исходные файлы ТУТ ↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓
add_executable(${CMAKE_PROJECT_NAME}
        Core/Src/main.c
        Core/Src/onewire.c
        Core/Src/ds18b20.c
        Core/Src/ssd1306.c     # <-- добавлено
        Core/Src/Font.c
        # Добавь другие C-файлы, если они есть
)

add_subdirectory(cmake/stm32cubemx)

# Временно убраны пустые target_*. Добавь обратно при необходимости.
# target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE ...)
# target_sources(${CMAKE_PROJECT_NAME} PRIVATE ...)
# target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ...)
# target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE ...)

list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

target_link_libraries(${CMAKE_PROJECT_NAME}
        stm32cubemx
)
