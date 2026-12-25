cmake_minimum_required(VERSION 3.16)

project(MemoryManagementUsingDoublyLL
        VERSION 1.0.0
        LANGUAGES CXX)

add_executable(memory_allocator
    src/main.cpp
    src/MemoryAllocator.cpp
    src/Benchmark.cpp
)

target_include_directories(memory_allocator PRIVATE src)
target_compile_features(memory_allocator PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(memory_allocator PRIVATE /W4)
else()
    target_compile_options(memory_allocator PRIVATE -Wall -Wextra -Wpedantic)
endif()
