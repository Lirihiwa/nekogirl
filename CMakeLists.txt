cmake_minimum_required(VERSION 3.24)
project(nekogirl)

set(CMAKE_CXX_STANDARD 20)

set(CPR_ENABLE_PSL OFF CACHE BOOL "" FORCE)
set(CPR_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CPR_SKIP_TESTS ON CACHE BOOL "" FORCE)

include(FetchContent)

set(BUILD_SHARED_LIBS OFF)
set(SFML_STATIC_LIBRARIES ON)

FetchContent_Declare(
        sfml
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1
)

FetchContent_Declare(
        cpr
        GIT_REPOSITORY https://github.com/libcpr/cpr.git
        GIT_TAG 1.10.5
)

FetchContent_Declare(
        json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3
)

set(CPR_ENABLE_PSL OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(cpr sfml json)

add_executable(nekogirl src/main.cpp
        src/widgets/Button.cpp
        src/widgets/Button.h
        src/widgets/Widget.cpp
        src/widgets/Widget.h
)

target_link_libraries(nekogirl PRIVATE sfml-graphics sfml-window sfml-system cpr::cpr nlohmann_json::nlohmann_json)