# Build internal libraries

# Executable
add_executable(${PROJECT_NAME} main.cpp)

# Link internal libraries
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        encoder
)

if (CMAKE_BUILD_TYPE STREQUAL "Debug" OR CMAKE_CONFIGURATION_TYPES STREQUAL "Debug")
    enable_sanitizers(${PROJECT_NAME})
endif()