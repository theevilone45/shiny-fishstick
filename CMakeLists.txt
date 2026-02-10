cmake_minimum_required(VERSION 4.1.2)
project(CppProjectTemplate LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
include(cmake/external/raylib.cmake)
include(cmake/external/argparse.cmake)
include(cmake/external/spdlog.cmake)
include(cmake/external/json.cmake)

include(cmake/plugin.cmake)
include(cmake/static_library.cmake)
include(cmake/binary.cmake)

add_subdirectory(plugins)
add_subdirectory(app)

