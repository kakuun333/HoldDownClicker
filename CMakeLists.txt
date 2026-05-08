cmake_minimum_required(VERSION 3.30)

project(HoldDownClicker LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")
include(BuildDefaults)

configure_cpp_defaults(STANDARD 23)
detect_platform(PLATFORM ARCH)

add_executable(${PROJECT_NAME} WIN32
        Source/main.cpp
        Source/MainWindowUi.cpp
        Source/MainWindowUi.h
        Source/MouseInput.cpp
        Source/MouseInput.h
        Source/Definitions.h
        Source/Resource.h
        Source/App.rc
)

target_include_directories(${PROJECT_NAME} PRIVATE
        Source
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        user32
        gdi32
        winmm
)
