find_package(PkgConfig REQUIRED)
pkg_check_modules(TESSERACT REQUIRED tesseract)
pkg_check_modules(LEPTONICA REQUIRED lept)

set(SOURCES
    src/main.cpp
    src/Categorizer.cpp
    src/Categorizer.h
    src/Category.h
    src/OcrScanner.cpp
    src/OcrScanner.h
)

add_executable(paragonometr ${SOURCES})

target_include_directories(paragonometr PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${TESSERACT_INCLUDE_DIRS}
    ${LEPTONICA_INCLUDE_DIRS}
)

target_link_libraries(paragonometr PRIVATE
    ${TESSERACT_LIBRARIES}
    ${LEPTONICA_LIBRARIES}
)

add_custom_command(TARGET paragonometr POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:paragonometr>"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/keywords.txt"
        "$<TARGET_FILE_DIR:paragonometr>/keywords.txt"
    COMMENT ""
)