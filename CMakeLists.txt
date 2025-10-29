cmake_minimum_required(VERSION 3.10)
project(NetworkServer)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Collect all source files
set(SOURCES
    index.cpp
    routes/request_response.cpp
    routes/hello_module.cpp
    routes/api_module.cpp
    routes/blog_module.cpp
    routes/blog_posts_module.cpp
    routes/blog_create_module.cpp
    routes/blog_about_module.cpp
    routes/blog_root_module.cpp
    routes/blog_post_view_module.cpp
    routes/blog_api_module.cpp
    routes/static_content_module.cpp
    routes/root_redirect_module.cpp
    routes/favicon_handler.cpp
    routes/database_manager.cpp
    sqlite/sqlite3.c
)

# Add executable
add_executable(server ${SOURCES})

# Include directories
target_include_directories(server PRIVATE sqlite)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(server ws2_32)
else()
    # On Unix-like systems, no additional libraries needed for basic socket operations
endif()

# Compiler-specific options
if(MSVC)
    target_compile_options(server PRIVATE /W4)
else()
    target_compile_options(server PRIVATE -Wall -Wextra -pedantic)
endif()

# Set output directory
set_target_properties(server PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Print build information
message(STATUS "Building NetworkServer")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Source files: ${SOURCES}")
