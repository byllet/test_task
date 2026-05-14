cmake_minimum_required(VERSION 3.16)
project(production_workshop)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(tests)

add_executable(${PROJECT_NAME} src/main.cpp src/workshop.cpp src/data_reader.cpp src/models.cpp)