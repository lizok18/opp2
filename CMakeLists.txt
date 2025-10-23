cmake_minimum_required(VERSION 3.10)
project(SixProject)

set(CMAKE_CXX_STANDARD 14)

# Основная программа
add_executable(main main.cpp src/six.cpp)

# Тесты
add_executable(tests tests/test_six.cpp src/six.cpp)
