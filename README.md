# ESP32-S3 IMU Demo

This project demonstrates reading accelerometer and gyroscope data from the ESP32-S3 development board and displaying it on the 1.28-inch round touch LCD.

## Hardware Requirements

- ESP32-S3 Development Board with 1.28-inch Round Touch LCD (Waveshare)
- USB Type-C cable for programming and power

## Features

- Real-time accelerometer data display (X, Y, Z axes)
- Real-time gyroscope data display (X, Y, Z axes)
- Clean UI using LVGL graphics library
- Serial output for debugging
- 100ms update rate

## Pin Configuration

The project uses the following pin assignments:

### Display (SPI)
- MOSI: GPIO 35
- SCLK: GPIO 36
- CS: GPIO 34
- DC: GPIO 37
- RST: GPIO 38

### IMU Sensor (I2C)
- SDA: GPIO 21
- SCL: GPIO 22

## Setup Instructions

### 1. Install PlatformIO

If you haven't installed PlatformIO yet, you can install it as a VS Code extension or use the CLI:

```bash
pip install platformio
```

### 2. Clone/Download this project

```bash
git clone <repository-url>
cd esp32-imu-demo
```

### 3. Build and Upload

Using PlatformIO CLI:
```bash
# Build the project
pio run

# Upload to ESP32-S3
pio run --target upload

# Monitor serial output
pio device monitor
```

Using VS Code with PlatformIO extension:
1. Open the project in VS Code
2. Click the PlatformIO icon in the sidebar
3. Click "Build" to compile
4. Click "Upload" to flash the ESP32-S3
5. Click "Monitor" to view serial output

### 4. Expected Behavior

After uploading:
1. The display will show "ESP32-S3 IMU Demo" at the top
2. Accelerometer data will be displayed in the center
3. Gyroscope data will be displayed below
4. Values will update in real-time as you move the device
5. Serial monitor will show the same data for debugging

## Troubleshooting

### IMU Not Found
If you see "Failed to find LSM6DS chip" in the serial monitor:
- Check that the I2C pins (21, 22) are correctly connected
- Verify the IMU sensor is properly soldered/connected
- Try different I2C addresses if your sensor uses a different one

### Display Issues
If the display doesn't work:
- Verify the SPI pins are correctly configured
- Check that the TFT_eSPI library is properly configured
- Ensure the display driver (ST7789) is correctly set

### Build Errors
- Make sure all required libraries are installed
- Check that the ESP32-S3 board package is installed
- Verify the platformio.ini configuration

## Libraries Used

- TFT_eSPI: Display driver
- LVGL: Graphics library
- Adafruit LSM6DS: IMU sensor driver
- Adafruit Unified Sensor: Sensor abstraction layer

## License

This project is open source and available under the MIT License.

## Contributing

Feel free to submit issues and enhancement requests!
