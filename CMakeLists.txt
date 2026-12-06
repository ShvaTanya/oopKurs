cmake_minimum_required(VERSION 3.16)
project(oopKurs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(organizer_core
        Record.cpp
        Task.cpp
        Note.cpp
        Organizer.cpp
)

add_executable(organizer_demo main.cpp)
target_link_libraries(organizer_demo PRIVATE organizer_core)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(oopKurs
        ui_main.cpp
        MainWindow.cpp
        RecordFile.cpp
        RecordFile.h
)
set_target_properties(oopKurs PROPERTIES WIN32_EXECUTABLE ON)
target_link_libraries(oopKurs PRIVATE organizer_core Qt6::Widgets)