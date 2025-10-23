cmake_minimum_required(VERSION 3.21)

project(ammis VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/ProjectOptions.cmake)
include(cmake/Warnings.cmake)
include(cmake/Sanitizers.cmake)
include(cmake/LTO.cmake)

ammis_setup_options()

if(AMMIS_ENABLE_IPO)
  ammis_enable_lto()
endif()

ammis_configure_sanitizers()

enable_testing()

find_package(spdlog CONFIG REQUIRED)
find_package(prometheus-cpp CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)
find_package(benchmark CONFIG REQUIRED)

add_subdirectory(src)
add_subdirectory(tests)
add_subdirectory(bench)
