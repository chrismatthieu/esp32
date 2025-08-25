#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_LSM6DS.h>

// Display setup
TFT_eSPI tft = TFT_eSPI();

// IMU sensor
Adafruit_LSM6DS lsm6ds;

void setup() {
    Serial.begin(115200);
    Serial.println("ESP32-S3 IMU Demo Starting...");

    // Initialize I2C for IMU
    Wire.begin(21, 22); // SDA=21, SCL=22 for ESP32-S3
    
    // Initialize IMU sensor
    if (!lsm6ds.begin_I2C()) {
        Serial.println("Failed to find LSM6DS chip");
        while (1) {
            delay(10);
        }
    }
    Serial.println("LSM6DS Found!");

    // Configure IMU
    lsm6ds.setAccelRange(LSM6DS_ACCEL_RANGE_2_G);
    lsm6ds.setGyroRange(LSM6DS_GYRO_RANGE_250_DPS);
    lsm6ds.setAccelDataRate(LSM6DS_RATE_104_HZ);
    lsm6ds.setGyroDataRate(LSM6DS_RATE_104_HZ);

    // Initialize display
    tft.begin();
    tft.setRotation(1); // Landscape orientation
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(2);

    // Draw title
    tft.setCursor(10, 10);
    tft.println("ESP32-S3 IMU Demo");

    Serial.println("Setup complete!");
}

void loop() {
    // Read sensor data
    sensors_event_t accel;
    sensors_event_t gyro;
    sensors_event_t temp;
    
    lsm6ds.getEvent(&accel, &gyro, &temp);

    // Clear previous data area
    tft.fillRect(10, 60, 220, 160, TFT_BLACK);
    
    // Display accelerometer data
    tft.setTextSize(1);
    tft.setCursor(10, 60);
    tft.println("Accelerometer (m/s^2):");
    tft.setTextSize(2);
    tft.setCursor(10, 80);
    tft.printf("X: %.2f", accel.acceleration.x);
    tft.setCursor(10, 100);
    tft.printf("Y: %.2f", accel.acceleration.y);
    tft.setCursor(10, 120);
    tft.printf("Z: %.2f", accel.acceleration.z);

    // Display gyroscope data
    tft.setTextSize(1);
    tft.setCursor(10, 150);
    tft.println("Gyroscope (rad/s):");
    tft.setTextSize(2);
    tft.setCursor(10, 170);
    tft.printf("X: %.2f", gyro.gyro.x);
    tft.setCursor(10, 190);
    tft.printf("Y: %.2f", gyro.gyro.y);
    tft.setCursor(10, 210);
    tft.printf("Z: %.2f", gyro.gyro.z);

    // Print to serial for debugging
    Serial.printf("Accel: X=%.2f Y=%.2f Z=%.2f | Gyro: X=%.2f Y=%.2f Z=%.2f\n",
                  accel.acceleration.x, accel.acceleration.y, accel.acceleration.z,
                  gyro.gyro.x, gyro.gyro.y, gyro.gyro.z);

    delay(200); // Update every 200ms
}
