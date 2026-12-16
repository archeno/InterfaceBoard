add_library(drivers STATIC
    at24c02/at24c02.c
    tca9535/tca9535.c
    tm1640/tm1640.c
    seg7/seg7_font.c
    seg7/seg_panel.c
)

target_include_directories(drivers PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/at24c02
    ${CMAKE_CURRENT_SOURCE_DIR}/tca9535
    ${CMAKE_CURRENT_SOURCE_DIR}/tm1640
    ${CMAKE_CURRENT_SOURCE_DIR}/seg7
)

target_link_libraries(drivers PUBLIC rtthread)
target_compile_options(drivers PRIVATE -Wall)
