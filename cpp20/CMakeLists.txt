add_library(cpp20)

target_sources(cpp20
    PUBLIC
        FILE_SET CXX_MODULES
        TYPE CXX_MODULES
        FILES
            cpp20.ixx

    PRIVATE
        common.cpp
        consumer.cpp
)

target_include_directories(cpp20
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(cpp20
    PUBLIC
        cxx_std_20
)

set_target_properties(cpp20 PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    CXX_SCAN_FOR_MODULES ON
    CXX_MODULE_STD ON
)

if(GSL_FOUND)
    target_compile_definitions(cpp20 PUBLIC GSL_ON)
    target_link_libraries(cpp20 PUBLIC GSL::gsl)
endif()
