// #include <TFT_eSPI.h>
// #include <SPI.h>
// #include "assets.h" // Pastikan file ini ada di folder sketch-mu

// TFT_eSPI tft = TFT_eSPI();

// // === Pengaturan Animasi ===
// const int STROKE_DURATION = 1000;
// const int FADE_DURATION = 500;
// const int HOLD_DURATION = 500;

// // === Fungsi Easing ===
// float easeInOutQuad(float t) {
//   return t < 0.5 ? 2 * t * t : 1 - pow(-2 * t + 2, 2) / 2;
// }

// void setup() {
//   tft.init();
//   tft.setRotation(0);
//   tft.fillScreen(TFT_BLACK);

//   // ===============================================
//   // ## TAHAP 1: Animasi Stroke Cepat & Efisien ##
//   // ===============================================
//   unsigned long startTime = millis();
//   int totalSegments = SUZUKI_S_PATH_LEN - 1; // Menggunakan #define dari assets.h

//   // Loop untuk animasi stroke...
//   // (Kode ini sama seperti sebelumnya dan sudah benar)
//   while (millis() - startTime < STROKE_DURATION) {
//     float progress = (float)(millis() - startTime) / STROKE_DURATION;
//     float easedProgress = easeInOutQuad(progress);
//     int segmentsToDraw = easedProgress * totalSegments;

//     if (segmentsToDraw > 0) {
//       int x0 = pgm_read_word(&suzuki_s_path[segmentsToDraw - 1][0]);
//       int y0 = pgm_read_word(&suzuki_s_path[segmentsToDraw - 1][1]);
//       int x1 = pgm_read_word(&suzuki_s_path[segmentsToDraw][0]);
//       int y1 = pgm_read_word(&suzuki_s_path[segmentsToDraw][1]);
//       tft.drawLine(x0, y0, x1, y1, TFT_WHITE);
//     }
//   }

//   // ==============================================================
//   // ## TAHAP 2: Animasi Fade In untuk Logo Solid (CARA BARU) ##
//   // ==============================================================
//   startTime = millis();
  
//   // Ganti x, y, w, h dengan posisi dan ukuran logomu
//   int logoX = 20, logoY = 20;
//   int logoW = SUZUKI_LOGO_SOLID_WIDTH;
//   int logoH = SUZUKI_LOGO_SOLID_HEIGHT;

//   // Buat sprite seukuran logo
//   TFT_eSprite logoSprite = TFT_eSprite(&tft);
//   logoSprite.createSprite(logoW, logoH);
  
//   // Atur byte swap jika perlu untuk gambar
//   logoSprite.setSwapBytes(true); 

//   while (millis() - startTime < FADE_DURATION) {
//     float progress = (float)(millis() - startTime) / FADE_DURATION;
//     uint8_t alpha = progress * 255; // Hitung tingkat transparansi (0-255)

//     // Isi sprite dengan warna hitam (latar belakang)
//     logoSprite.fillScreen(TFT_BLACK);

//     // Tempelkan gambar logo ke dalam sprite
//     logoSprite.pushImage(0, 0, logoW, logoH, suzuki_logo_solid);

//     // "Timpa" sprite tersebut ke layar dengan efek alpha blend
//     // Fungsi ini mencampur sprite dengan apa yang sudah ada di layar
//     logoSprite.pushSprite(logoX, logoY, alpha);

//     delay(5);
//   }
  
//   // Hapus sprite dari memori setelah selesai
//   logoSprite.deleteSprite();

//   // Tampilkan gambar solid 100% di akhir untuk memastikan sempurna
//   tft.setSwapBytes(true);
//   tft.pushImage(logoX, logoY, logoW, logoH, suzuki_logo_solid);
  
//   // ===============================================
//   // ## TAHAP 3: Tahan Logo & Selesai ##
//   // ===============================================
//   delay(HOLD_DURATION);
// }

// void loop() {
// }