cmake_minimum_required(VERSION 3.14)
project(my_project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=maybe-uninitialized")

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.0
    TLS_VERIFY false
)

FetchContent_MakeAvailable(googletest)

add_library(${CMAKE_PROJECT_NAME}_lib INTERFACE)
target_sources(${CMAKE_PROJECT_NAME}_lib INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ListMemoryResource.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Queue.hpp
)
target_include_directories(${CMAKE_PROJECT_NAME}_lib INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
add_executable(${CMAKE_PROJECT_NAME}_exe main.cpp)

target_link_libraries(${CMAKE_PROJECT_NAME}_exe PRIVATE ${CMAKE_PROJECT_NAME}_lib)

enable_testing()
add_executable(tests tests/test.cpp)
target_link_libraries(tests ${CMAKE_PROJECT_NAME}_lib gtest_main)

add_test(NAME MyProjectTests COMMAND tests)

