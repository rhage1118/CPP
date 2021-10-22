# ==============================================================================
# toolchain_llvm.cmake
#
# Purpose:
#   Configures CMake to build with the Ninja generator and LLVM Clang
#   (required for C++20 module dependency scanning via clang-scan-deps).
#   - On macOS: uses keg-only Homebrew LLVM, libc++.modules.json (for
#               `import std;`), macOS SDK sysroot, and Homebrew's GSL library.
#   - On Linux: uses system clang/clang++ from PATH.
#
# Prerequisites:
#   macOS: brew install ninja llvm gsl
#   Linux: sudo apt install ninja-build clang clang-tools libc++-dev libc++abi-dev libgsl-dev
#
# How to use (from repo root):
#   1. Remove old build directories if switching compilers/generators:
#        rm -rf build_llvm_debug build_llvm_release
#   2. Configure Debug (with symbols, -O0):
#        cmake -S . -B build_llvm_debug -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchain_llvm.cmake -DCMAKE_BUILD_TYPE=Debug
#   3. Configure Release (optimized, strict warnings):
#        cmake -S . -B build_llvm_release -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchain_llvm.cmake -DCMAKE_BUILD_TYPE=Release
#   4. Build:
#        cmake --build build_llvm_debug -v
#        cmake --build build_llvm_release -v
#
# What each option does:
#   -S .                                        Source directory (repo root)
#   -B build_llvm_debug / build_llvm_release    Out-of-source build directories
#   -G Ninja                                    Use Ninja generator (needed on first
#                                               configure; CMake doesn't let toolchain
#                                               files override -G before it is read)
#   -DCMAKE_TOOLCHAIN_FILE=toolchain_llvm.cmake Load compiler, SDK, and prefix paths
#   -DCMAKE_BUILD_TYPE=Debug / Release          Select build configuration
# ==============================================================================

if(APPLE)
    # macOS: Homebrew LLVM Clang (keg-only; AppleClang lacks full module support)
    set(CMAKE_C_COMPILER "/opt/homebrew/opt/llvm/bin/clang")
    set(CMAKE_CXX_COMPILER "/opt/homebrew/opt/llvm/bin/clang++")

    # Point CMake to Homebrew LLVM's libc++.modules.json for `import std;`
    set(CMAKE_CXX_STDLIB_MODULES_JSON "/opt/homebrew/opt/llvm/lib/c++/libc++.modules.json"
        CACHE FILEPATH "Path to libc++.modules.json")

    # Ensure linker uses Homebrew's libc++ (and embeds rpath so the binary runs cleanly)
    add_link_options(-L/opt/homebrew/opt/llvm/lib/c++ -Wl,-rpath,/opt/homebrew/opt/llvm/lib/c++)

    # macOS SDK sysroot for keg-only Homebrew LLVM
    execute_process(
        COMMAND xcrun --show-sdk-path
        OUTPUT_VARIABLE MACOS_SDK_PATH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    set(CMAKE_OSX_SYSROOT "${MACOS_SDK_PATH}" CACHE PATH "macOS SDK path" FORCE)

    # Homebrew packages (e.g., GSL)
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/gsl")
else()
    # Linux: use Clang from PATH
    set(CMAKE_C_COMPILER "clang")
    set(CMAKE_CXX_COMPILER "clang++")
endif()
