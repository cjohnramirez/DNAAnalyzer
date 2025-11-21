cmake_minimum_required(VERSION 3.10)
project(DNAAnalyzer VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# Include directories
include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/automata
    ${PROJECT_SOURCE_DIR}/include/core
    ${PROJECT_SOURCE_DIR}/include/cli
)

# Source files
set(SOURCES
    src/main.cpp
    src/cli/CLI.cpp
    src/core/SequenceAnalyzer.cpp
    src/automata/FiniteAutomaton.cpp
    src/automata/PushdownAutomaton.cpp
)

# Create executable
add_executable(dna_analyzer ${SOURCES})

# Installation
install(TARGETS dna_analyzer DESTINATION bin)

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")