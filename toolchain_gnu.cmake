# ==============================================================================
# toolchain_gnu.cmake
#
# Purpose:
#   Configures CMake to build with the Ninja generator and the GNU compiler
#   toolchain (gcc / g++). Ninja is used so CMake's native C++20 module
#   dependency scanning (FILE_SET CXX_MODULES) works properly.
#
# Prerequisites:
#   Debian/Ubuntu: sudo apt install build-essential cmake ninja-build libgsl-dev
#   macOS:         brew install gcc cmake ninja gsl
#
# How to use (from repo root):
#   1. Remove any old build directories if switching compilers/generators:
#        rm -rf build_gnu_debug build_gnu_release
#   2. Configure Debug (with symbols, -O0):
#        cmake -S . -B build_gnu_debug -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchain_gnu.cmake -DCMAKE_BUILD_TYPE=Debug
#   3. Configure Release (optimized, strict warnings):
#        cmake -S . -B build_gnu_release -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchain_gnu.cmake -DCMAKE_BUILD_TYPE=Release
#   4. Build the project (use -v for verbose output):
#        cmake --build build_gnu_debug -v
#        cmake --build build_gnu_release -v
#
# What each option does:
#   -S .                                        Source directory (repo root)
#   -B build_gnu_debug / build_gnu_release      Out-of-source build directories
#   -G Ninja                                    Use Ninja generator (needed on first
#                                               configure; CMake doesn't let toolchain
#                                               files override -G before it is read)
#   -DCMAKE_TOOLCHAIN_FILE=toolchain_gnu.cmake  Load GNU compiler settings (gcc / g++)
#   -DCMAKE_BUILD_TYPE=Debug / Release          Select build configuration
#   -v                                          Verbose build output (Ninja runs in
#                                               parallel by default, unlike Make's -j)
# ==============================================================================

set(CMAKE_GENERATOR "Ninja" CACHE STRING "Generator" FORCE)

if(APPLE)
    set(CMAKE_C_COMPILER "/opt/homebrew/bin/gcc-16")
    set(CMAKE_CXX_COMPILER "/opt/homebrew/bin/g++-16")
else()
    set(CMAKE_C_COMPILER "gcc")
    set(CMAKE_CXX_COMPILER "g++")
endif()
