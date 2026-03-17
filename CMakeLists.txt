cmake_minimum_required(VERSION 3.15)
project(AtomicQueue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -O3 -march=native)

add_library(atomic_queue INTERFACE)
target_include_directories(atomic_queue INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(atomic_queue_demo src/main.cpp)
target_link_libraries(atomic_queue_demo PRIVATE atomic_queue)