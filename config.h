// =======================================================
//        FILE KONFIGURASI UNTUK PROYEK SPEEDOSMASH
// =======================================================
#ifndef CONFIG_H
#define CONFIG_H

// --- Konfigurasi Pin Layar TFT GC9A01 ---
#define TFT_CS    15
#define TFT_DC    2
#define TFT_RES   4
#define TFT_BLK   27 // Pin untuk kontrol backlight

// --- Konfigurasi Pin LED Strip WS2812B ---
#define LED_PIN   13
#define NUM_LEDS  14 // Sesuaikan dengan jumlah LED-mu

// --- Konfigurasi Pin Sensor & Input ---
#define HALL_SENSOR_PIN   14 // Sensor kecepatan
#define RPM_PULSER_PIN    12 // Sinyal dari pulser
#define NAV_UP_PIN        32 
#define NAV_DOWN_PIN      33
#define NAV_LEFT_PIN      25
#define NAV_RIGHT_PIN     26
#define NAV_CENTER_PIN    27 // Hati-hati, sama dengan TFT_BLK. Pilih pin lain jika BLK dikontrol.

// --- Konfigurasi Pin Input Sinyal Gear ---
#define GEAR_N_PIN  34
#define GEAR_1_PIN  35
#define GEAR_2_PIN  19
#define GEAR_3_PIN  17
#define GEAR_4_PIN  16

// --- Konfigurasi Pin RTC DS1307 ---
#define RTC_SDA_PIN 21
#define RTC_SCL_PIN 22

#endif