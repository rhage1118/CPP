
add_library(cpp11 SHARED)

target_sources(cpp11
    PRIVATE
        include/DerivedVehicle.hpp
        include/Tire.hpp
        include/Vehicle.hpp
        include/Wheel.hpp
        src/common.cpp
        src/DerivedVehicle.cpp
        src/Vehicle.cpp
        src/Wheel.cpp
)

target_include_directories(cpp11
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(cpp11
    PUBLIC
        cxx_std_11
)

set_target_properties(cpp11 PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

install(TARGETS cpp11)
