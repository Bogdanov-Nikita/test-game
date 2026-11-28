cmake_minimum_required(VERSION 3.15)
project(nightmare-realm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Pure game logic (no Windows dependencies) - ready for unit tests.
add_library(game_core STATIC
    Array2D.cpp
    Specification.cpp
    Game.cpp
)
target_include_directories(game_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

if(WIN32)
    add_executable(nightmare-realm WIN32 main.cpp)
    target_link_libraries(nightmare-realm PRIVATE game_core gdiplus)
    target_compile_definitions(nightmare-realm PRIVATE UNICODE _UNICODE)
else()
    message(STATUS "GUI target is built on Windows only; game_core is available for tests.")
endif()
