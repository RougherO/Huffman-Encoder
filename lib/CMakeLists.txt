add_library(encoder
    STATIC
        hufftree.cpp
        encoder.cpp
        decoder.cpp
)

target_include_directories(encoder
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)