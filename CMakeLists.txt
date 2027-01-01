cmake_minimum_required(VERSION 3.16)

# Project Name
set(PROJECT_NAME "TicTacToe")

# Dependency Versions
set(HTTPLIB_VERSION "v0.18.1")
set(NLOHMANN_JSON_VERSION "v3.12.0")

# Use modern C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# # Keep MSVC away from MSYS2's headers and libraries
# if(MSVC)
#     set(CMAKE_IGNORE_PREFIX_PATH "C:/msys64/ucrt64;C:/msys64/mingw64;C:/msys64/usr")
# endif()

# Options
option(USE_FAST_FETCH "Fast fetch mode" ON)

# Plain HTTP to localhost needs none of httplib's optional libraries
set(HTTPLIB_USE_OPENSSL_IF_AVAILABLE OFF)
set(HTTPLIB_USE_ZLIB_IF_AVAILABLE OFF)
set(HTTPLIB_USE_BROTLI_IF_AVAILABLE OFF)
set(HTTPLIB_USE_ZSTD_IF_AVAILABLE OFF)

project(${PROJECT_NAME} VERSION 2.0 LANGUAGES CXX)

# Treat the project root as source dir
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_SOURCE_DIR}/header)

# Collect sources
file(GLOB_RECURSE SOURCE_FILES
    "${SRC_DIR}/*.cpp"
)

# Create executable
add_executable(${PROJECT_NAME} 
              ${SOURCE_FILES}
)


# Dependencies via FetchContent
include(FetchContent)
set(FETCHCONTENT_UPDATES_DISCONNECTED ON CACHE BOOL "Disable update step")

if(USE_FAST_FETCH)
    message(STATUS "FAST MODE: Downloading compressed archives")
    FetchContent_Declare(
            httplib
            URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/${HTTPLIB_VERSION}.tar.gz
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_Declare(
            nlohmann_json
            URL https://github.com/nlohmann/json/releases/download/${NLOHMANN_JSON_VERSION}/include.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
else()
    message(STATUS "GIT MODE: Cloning full repositories")
    FetchContent_Declare(
            httplib
            GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
            GIT_TAG ${HTTPLIB_VERSION}
    )
    FetchContent_Declare(
            nlohmann_json
            GIT_REPOSITORY https://github.com/nlohmann/json.git
            GIT_TAG ${NLOHMANN_JSON_VERSION}
    )
endif()
FetchContent_MakeAvailable(httplib)
FetchContent_MakeAvailable(nlohmann_json)

# Create interface target for json if using fast fetch
if(USE_FAST_FETCH AND NOT TARGET nlohmann_json::nlohmann_json)
    add_library(nlohmann_json INTERFACE)
    target_include_directories(nlohmann_json INTERFACE ${nlohmann_json_SOURCE_DIR}/include)
    add_library(nlohmann_json::nlohmann_json ALIAS nlohmann_json)
endif()

# Include headers
target_include_directories(${PROJECT_NAME} PRIVATE
    ${INC_DIR}/core
    ${INC_DIR}/ai
)

# Link Libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
        httplib::httplib
        nlohmann_json::nlohmann_json
)

# Place binary in build/bin
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Default build type
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# MSYS/MinGW-specific: ensure .exe suffix on Windows
if(WIN32)
  set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "TicTacToe")
endif()
