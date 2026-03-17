# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)
set(IDF_TARGET esp32s3)
set(COMPONENTS main esp_common log freertos esp_hw_support esp_system esp_rom newlib soc)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(pot-controlled-pwm)
