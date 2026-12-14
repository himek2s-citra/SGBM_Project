
cmake_minimum_required(VERSION 3.20)

project(SGBM_Project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(sgbm_app
    src/main.cpp
)

target_include_directories(sgbm_app PRIVATE
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(sgbm_app PRIVATE
    ${OpenCV_LIBS}
)
