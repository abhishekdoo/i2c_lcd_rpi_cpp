cmake_minimum_required(VERSION 3.10)
project(i2c_lcd_rpi_cpp)

set(CMAKE_CXX_STANDARD 17)

add_executable(i2c_lcd_rpi_cpp lcd_i2c_wordwrap.cpp)
