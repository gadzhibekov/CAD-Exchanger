cmake_minimum_required(VERSION 3.12)
project(CurvesDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_library(curves SHARED src/curves.cpp)
target_include_directories(curves PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(curves_app app/main.cpp)
target_link_libraries(curves_app PRIVATE curves)

if(WIN32)
    set_target_properties(curves PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
else()
    set_target_properties(curves PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
endif()