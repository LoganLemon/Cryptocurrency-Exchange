#!/bin/bash

echo "Building Cryptocurrency Exchange Simulator..."
echo

# Check if make is available
if command -v make &> /dev/null; then
    echo "Using make..."
    make
    if [ $? -eq 0 ]; then
        echo
        echo "Build successful! Run ./Simulator to start the application."
    else
        echo
        echo "Build failed with make. Trying direct compilation..."
        # Fallback to direct compilation
        if command -v g++ &> /dev/null; then
            echo "Using g++ compiler..."
            g++ -o Simulator main.cpp exchange.cpp utility.cpp -Wall -std=c++23
            if [ $? -eq 0 ]; then
                echo "Build successful! Run ./Simulator to start the application."
            else
                echo "Build failed with g++. Please check for compilation errors."
            fi
        fi
    fi
    exit 0
fi

# Check if g++ is available
if command -v g++ &> /dev/null; then
    echo "Using g++ compiler..."
    g++ -o Simulator main.cpp exchange.cpp utility.cpp -Wall -std=c++23
    if [ $? -eq 0 ]; then
        echo
        echo "Build successful! Run ./Simulator to start the application."
    else
        echo
        echo "Build failed with g++. Please check for compilation errors."
    fi
    exit 0
fi

# Check if clang++ is available
if command -v clang++ &> /dev/null; then
    echo "Using clang++ compiler..."
    clang++ -o Simulator main.cpp exchange.cpp utility.cpp -Wall -std=c++23
    if [ $? -eq 0 ]; then
        echo
        echo "Build successful! Run ./Simulator to start the application."
    else
        echo
        echo "Build failed with clang++. Please check for compilation errors."
    fi
    exit 0
fi

echo "No suitable C++ compiler found."
echo
echo "Please install one of the following:"
echo "1. GCC (g++ compiler)"
echo "2. Clang (clang++ compiler)"
echo "3. Make utility"
echo
echo "Installation commands:"
echo "Ubuntu/Debian:    sudo apt install build-essential"
echo "CentOS/RHEL:      sudo yum groupinstall 'Development Tools'"
echo "Fedora:           sudo dnf groupinstall 'Development Tools'"
echo "Arch Linux:       sudo pacman -S base-devel"
echo "macOS:            xcode-select --install"
echo
echo "For detailed installation instructions, see README.md"
