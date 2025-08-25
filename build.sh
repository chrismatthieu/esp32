#!/bin/bash

echo "ESP32-S3 IMU Demo Build Script"
echo "=============================="

# Check if PlatformIO is installed
if ! command -v pio &> /dev/null; then
    echo "Error: PlatformIO not found. Please install PlatformIO first."
    echo "Install with: pip install platformio"
    exit 1
fi

# Check if device is connected
if ! pio device list | grep -q "esp32"; then
    echo "Warning: No ESP32 device found. Make sure your device is connected."
    echo "Available devices:"
    pio device list
    echo ""
fi

# Build the project
echo "Building project..."
pio run

if [ $? -eq 0 ]; then
    echo "Build successful!"
    
    # Ask user if they want to upload
    read -p "Do you want to upload to ESP32-S3? (y/n): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        echo "Uploading to ESP32-S3..."
        pio run --target upload
        
        if [ $? -eq 0 ]; then
            echo "Upload successful!"
            
            # Ask user if they want to monitor
            read -p "Do you want to monitor serial output? (y/n): " -n 1 -r
            echo
            if [[ $REPLY =~ ^[Yy]$ ]]; then
                echo "Starting serial monitor (Ctrl+C to stop)..."
                pio device monitor
            fi
        else
            echo "Upload failed!"
        fi
    fi
else
    echo "Build failed!"
    exit 1
fi
