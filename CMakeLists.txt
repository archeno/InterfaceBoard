cmake_minimum_required(VERSION 3.20)

set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cmake/toolchain_arm_gcc.cmake CACHE FILEPATH "Toolchain file")
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(interface_board VERSION 0.1.0 LANGUAGES C CXX ASM)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(GD32_LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/bsp/gd32f425/linker_scripts/gd32f425.ld)

add_subdirectory(libraries)
add_subdirectory(drivers)
add_subdirectory(bsp)

add_executable(${PROJECT_NAME} $<TARGET_OBJECTS:bsp_startup>)
add_subdirectory(applications)

target_link_libraries(${PROJECT_NAME} PRIVATE bsp rtthread gd32f4xx_hal drivers)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall)

set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".elf")

target_link_options(${PROJECT_NAME} PRIVATE
    "-T${GD32_LINKER_SCRIPT}"
    "-Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map,--cref"
    "-Wl,--no-warn-rwx-segments"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    COMMENT "Generating ${PROJECT_NAME}.bin / ${PROJECT_NAME}.hex"
)
