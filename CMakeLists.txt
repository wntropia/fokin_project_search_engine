cmake_minimum_required(VERSION 3.14...3.24)
project(search_engine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
include(FetchContent)

FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)

set(OPENXLSX_BUILD_SAMPLES OFF CACHE BOOL "")
set(OPENXLSX_BUILD_TESTS OFF CACHE BOOL "")
set(OPENXLSX_BUILD_BENCHMARKS OFF CACHE BOOL "")
FetchContent_Declare(openxlsx
    URL https://github.com/troldal/OpenXLSX/archive/refs/tags/v0.5.1.zip
)
FetchContent_MakeAvailable(json openxlsx)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(search_lib src/reader.cpp src/csv.cpp src/json.cpp src/xlsx.cpp src/search.cpp src/spellcheck.cpp)
target_include_directories(search_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(search_lib PRIVATE nlohmann_json::nlohmann_json OpenXLSX::OpenXLSX)

add_executable(search apps/main.cpp)
target_link_libraries(search PRIVATE search_lib)
set_target_properties(search PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/apps")
