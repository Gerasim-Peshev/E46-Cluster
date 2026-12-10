cmake_minimum_required(VERSION 3.21)
project(E46Cluster VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(CLUSTER_SIMULATOR "Build the desktop simulator panel" ON)
option(CLUSTER_BUILD_TESTS "Build the test suite" OFF)

find_package(Qt6 6.4 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)
qt_standard_project_setup()

add_subdirectory(qml)
add_subdirectory(app)

if(CLUSTER_BUILD_TESTS)
    enable_testing()
    find_package(Qt6 6.4 REQUIRED COMPONENTS Test)
    add_subdirectory(tests)
endif()
