cmake_minimum_required(VERSION 3.16)
project(FileManager LANGUAGES CXX)

set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

add_executable(FileManager main.cpp filemanager.cpp filemanager.h storageadvisor.cpp storageadvisor.h aiapiclient.cpp aiapiclient.h resources.qrc)
target_link_libraries(FileManager PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network)
