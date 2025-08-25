#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_LSM6DS.h>

// Display and LVGL setup
TFT_eSPI tft = TFT_eSPI();
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[TFT_WIDTH * 10];
static lv_color_t buf2[TFT_WIDTH * 10];

// IMU sensor
Adafruit_LSM6DS lsm6ds;

// LVGL display driver
static void disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

// LVGL objects
lv_obj_t *accel_label;
lv_obj_t *gyro_label;
lv_obj_t *title_label;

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

    // Initialize LVGL
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, TFT_WIDTH * 10);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = TFT_WIDTH;
    disp_drv.ver_res = TFT_HEIGHT;
    disp_drv.flush_cb = disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    // Create UI elements
    title_label = lv_label_create(lv_scr_act());
    lv_label_set_text(title_label, "ESP32-S3 IMU Demo");
    lv_obj_align(title_label, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_16, 0);

    accel_label = lv_label_create(lv_scr_act());
    lv_label_set_text(accel_label, "Accelerometer:\nX: 0.00 Y: 0.00 Z: 0.00");
    lv_obj_align(accel_label, LV_ALIGN_CENTER, 0, -20);
    lv_obj_set_style_text_font(accel_label, &lv_font_montserrat_14, 0);

    gyro_label = lv_label_create(lv_scr_act());
    lv_label_set_text(gyro_label, "Gyroscope:\nX: 0.00 Y: 0.00 Z: 0.00");
    lv_obj_align(gyro_label, LV_ALIGN_CENTER, 0, 40);
    lv_obj_set_style_text_font(gyro_label, &lv_font_montserrat_14, 0);

    Serial.println("Setup complete!");
}

void loop() {
    // Read sensor data
    sensors_event_t accel;
    sensors_event_t gyro;
    sensors_event_t temp;
    
    lsm6ds.getEvent(&accel, &gyro, &temp);

    // Update accelerometer display
    char accel_text[100];
    snprintf(accel_text, sizeof(accel_text), 
             "Accelerometer:\nX: %.2f Y: %.2f Z: %.2f", 
             accel.acceleration.x, accel.acceleration.y, accel.acceleration.z);
    lv_label_set_text(accel_label, accel_text);

    // Update gyroscope display
    char gyro_text[100];
    snprintf(gyro_text, sizeof(gyro_text), 
             "Gyroscope:\nX: %.2f Y: %.2f Z: %.2f", 
             gyro.gyro.x, gyro.gyro.y, gyro.gyro.z);
    lv_label_set_text(gyro_label, gyro_text);

    // Print to serial for debugging
    Serial.printf("Accel: X=%.2f Y=%.2f Z=%.2f | Gyro: X=%.2f Y=%.2f Z=%.2f\n",
                  accel.acceleration.x, accel.acceleration.y, accel.acceleration.z,
                  gyro.gyro.x, gyro.gyro.y, gyro.gyro.z);

    // Handle LVGL tasks
    lv_timer_handler();
    
    delay(100); // Update every 100ms
}
