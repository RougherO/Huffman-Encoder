cmake_minimum_required(VERSION 3.20..4.0)
project(HufEncoder LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(common)
include(sanitizers)

# External libraries with cmake script
subdirs(
    lib
    src
)