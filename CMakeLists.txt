cmake_minimum_required(VERSION 4.5)

project(magic_proof VERSION 1.0)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type (Debug or Release)" FORCE)
endif()

add_compile_options(
    "$<$<CONFIG:Debug>:-O0;-g>"
    "$<$<CONFIG:Release>:-O3;-DNDEBUG;-Wall;-Wextra;-Wpedantic;-Werror>"
)

# Global fallback standard for any target that doesn't override it
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# eg: -DEXTRA=-fsanitize=address
message(NOTICE "-- EXTRA: `${EXTRA}`")
if(DEFINED "EXTRA")
    add_compile_options(${EXTRA})
    add_link_options(${EXTRA})
endif()

# Find shared packages once at the root so all subfolders can use them
find_package(GSL)
if(GSL_FOUND)
    message(STATUS "Found GSL: ${GSL_INCLUDE_DIRS}")
endif()

add_executable(magic_proof)

target_sources(magic_proof
    PRIVATE
        main.cpp
        toolchain_gnu.cmake
        toolchain_llvm.cmake
)

if(GSL_FOUND)
    target_compile_definitions(magic_proof PUBLIC GSL_ON)
    target_link_libraries(magic_proof PUBLIC GSL::gsl)
endif()

# Include and link standard-specific folders based on CMAKE_CXX_STANDARD
if(CMAKE_CXX_STANDARD GREATER_EQUAL 11 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cpp11/CMakeLists.txt")
    add_subdirectory(cpp11)
    target_link_libraries(magic_proof PUBLIC cpp11)
    add_dependencies(magic_proof cpp11)
endif()

if(CMAKE_CXX_STANDARD GREATER_EQUAL 14 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cpp14/CMakeLists.txt")
    add_subdirectory(cpp14)
    target_link_libraries(magic_proof PUBLIC cpp14)
    add_dependencies(magic_proof cpp14)
endif()

if(CMAKE_CXX_STANDARD GREATER_EQUAL 17 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cpp17/CMakeLists.txt")
    add_subdirectory(cpp17)
    target_link_libraries(magic_proof PUBLIC cpp17)
    add_dependencies(magic_proof cpp17)
endif()

if(CMAKE_CXX_STANDARD GREATER_EQUAL 20 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cpp20/CMakeLists.txt")
    add_subdirectory(cpp20)
    target_link_libraries(magic_proof PUBLIC cpp20)
    add_dependencies(magic_proof cpp20)
endif()

install(TARGETS magic_proof)
