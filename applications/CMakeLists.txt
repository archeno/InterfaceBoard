target_sources(${PROJECT_NAME} PRIVATE
    main.c
    app_hw.c
    app_display.c
    app_storage.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
