cmake_minimum_required(VERSION 3.10)
project(InventoryManagement)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/Product.cpp
    src/Order.cpp
    src/InventoryService.cpp
    src/Utils.cpp
    src/main.cpp
)

# Create executable
add_executable(inventory_app ${SOURCES})

# For Windows, ensure console output works properly
if(WIN32)
    target_compile_definitions(inventory_app PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

