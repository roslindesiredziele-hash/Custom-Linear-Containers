cmake_minimum_required(VERSION 3.20)

project(LinearContainersLibrary LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

if(MSVC)
    add_compile_options(/EHsc /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(ENABLE_SANITIZERS)
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
            add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
            add_link_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        else()
            message(FATAL_ERROR "ENABLE_SANITIZERS is supported only with GCC or Clang on Linux")
        endif()
    endif()
endif()

enable_testing()

add_library(Vec Custom_Vector/src/Vec.cpp)
target_include_directories(Vec PUBLIC Custom_Vector/src)

add_library(LinkedList Linked_List/src/LinkedList.cpp)
target_include_directories(LinkedList PUBLIC Linked_List/src)

add_executable(Vec_TDD Custom_Vector/tests/Vec_TDD.cpp)
target_link_libraries(Vec_TDD PRIVATE Vec)
target_include_directories(Vec_TDD PRIVATE Custom_Vector/src external)

add_executable(LinkedList_TDD Linked_List/tests/LinkedList_TDD.cpp)
target_link_libraries(LinkedList_TDD PRIVATE LinkedList)
target_include_directories(LinkedList_TDD PRIVATE Linked_List/src external)

add_test(NAME VecTests COMMAND Vec_TDD)
add_test(NAME LinkedListTests COMMAND LinkedList_TDD)
