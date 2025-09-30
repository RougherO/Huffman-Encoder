add_library(encoder
    STATIC
        encoder.cpp
        hufftree.cpp
)

target_include_directories(encoder
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)