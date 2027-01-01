add_library(cpp17 STATIC)

target_sources(cpp17
    PRIVATE
        common.cpp
        VehicleSpec.cpp
)

# Add this folder to the path for compiler
target_include_directories(cpp17
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# The headers have cpp17 headers, including them in the compile requires compiler to be 17
target_compile_features(cpp17
    PUBLIC
        cxx_std_17
)

# Make the files require c++17 for this folder
set_target_properties(cpp17 PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
