#!/bin/bash

# Build and Run Script for Linux/Mac

echo "================================================"
echo "Building Inventory Management System"
echo "================================================"

# Check if g++ is available
if ! command -v g++ &> /dev/null; then
    echo "ERROR: g++ not found. Please install g++."
    exit 1
fi

# Create obj directory if it doesn't exist
mkdir -p obj

echo ""
echo "Compiling source files..."
g++ -std=c++17 -Wall -Iinclude -c src/Product.cpp -o obj/Product.o
g++ -std=c++17 -Wall -Iinclude -c src/Order.cpp -o obj/Order.o
g++ -std=c++17 -Wall -Iinclude -c src/InventoryService.cpp -o obj/InventoryService.o
g++ -std=c++17 -Wall -Iinclude -c src/Utils.cpp -o obj/Utils.o
g++ -std=c++17 -Wall -Iinclude -c src/main.cpp -o obj/main.o

if [ $? -ne 0 ]; then
    echo ""
    echo "ERROR: Compilation failed!"
    exit 1
fi

echo ""
echo "Linking..."
g++ -std=c++17 -o inventory_app obj/Product.o obj/Order.o obj/InventoryService.o obj/Utils.o obj/main.o

if [ $? -ne 0 ]; then
    echo ""
    echo "ERROR: Linking failed!"
    exit 1
fi

echo ""
echo "================================================"
echo "Build successful! Running application..."
echo "================================================"
echo ""

./inventory_app

echo ""
echo "================================================"
echo "Application finished"
echo "================================================"

