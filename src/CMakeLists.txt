cmake_minimum_required(VERSION 3.16)
project(SmartHome VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(SmartHome
    main.cpp
    mainwindow.h
    mainwindow.cpp
    Time.h Time.cpp
    Device.h Device.cpp
    Light.h Light.cpp
    Curtain.h Curtain.cpp
    Thermostat.h Thermostat.cpp
    SmartHome.h SmartHome.cpp
    Storage.h Storage.cpp
)

target_link_libraries(SmartHome PRIVATE Qt6::Widgets)

set_target_properties(SmartHome PROPERTIES
    MACOSX_BUNDLE ON
)