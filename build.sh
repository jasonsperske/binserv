# Network Server Build Script

echo "Building Network Server..."

# Create build directory
if [ ! -d "build" ]; then
    mkdir build
fi

cd build

# Configure with CMake
cmake ..

# Build the project
cmake --build . --config Release

echo "Build complete! Executable is in build/bin/"
echo "Run with: ./build/bin/server"
