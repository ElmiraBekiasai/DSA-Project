cmake_minimum_required(VERSION 3.10)
project(MeetupStarter CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(meetup_core STATIC
    src/Graph.cpp
    src/HashTable.cpp
    src/Commands.cpp
    src/BestCafes.cpp
)

target_include_directories(meetup_core PUBLIC src)
add_executable(meetup src/main.cpp)
target_link_libraries(meetup PRIVATE meetup_core)

if(MSVC)
    target_compile_options(meetup PRIVATE /W4)
else()
    target_compile_options(meetup PRIVATE -Wall -Wextra)
endif()

if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.16")
    add_subdirectory(src/gui)
endif()
