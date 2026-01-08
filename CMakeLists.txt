cmake_minimum_required(VERSION 3.10)
project(DeliverySystem)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Collect all source files
file(GLOB SOURCES "src/*.cpp")

# Create executable
add_executable(delivery_system ${SOURCES})
