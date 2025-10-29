# Windows Build Script

Write-Host "Building Network Server..."

# Create build directory
if (!(Test-Path "build")) {
    New-Item -ItemType Directory -Name "build"
}

Set-Location build

# Configure with CMake
cmake ..

# Build the project
cmake --build . --config Release

Write-Host "Build complete! Executable is in build/bin/"
Write-Host "Run with: .\build\bin\Release\server.exe"

Set-Location ..
