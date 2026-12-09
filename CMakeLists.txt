cmake_minimum_required(VERSION 3.16)
project(kursovaya VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(LOGIC_SOURCES
    syntaxhighlighter.cpp syntaxhighlighter.h
    textfile.cpp textfile.h
)
add_executable(kursovaya WIN32 MACOSX_BUNDLE
    main.cpp mainwindow.cpp mainwindow.h
    ${LOGIC_SOURCES}
)
target_link_libraries(kursovaya PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
set_target_properties(kursovaya PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.kursovaya
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
)

include(CTest)
option(ENABLE_COVERAGE "Покрытие кода тестами" OFF)
if(BUILD_TESTING)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)
    add_executable(editor_logic_tests tests/editorlogictest.cpp ${LOGIC_SOURCES})
    target_include_directories(editor_logic_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(editor_logic_tests PRIVATE Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Test)

    if(ENABLE_COVERAGE)
        if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
            message(FATAL_ERROR "Для подсчёта покрытия выберите g++.")
        endif()
        target_compile_options(editor_logic_tests PRIVATE --coverage)
        target_link_options(editor_logic_tests PRIVATE --coverage)
    endif()

    add_test(NAME editor_logic COMMAND editor_logic_tests)
    set_tests_properties(editor_logic PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()
