#include <TFT_eSPI.h>
#include <SPI.h>
#include "FS.h"
#include "LittleFS.h" // Menggunakan LittleFS
#include "assets.h"   // Memanggil aset gambar kita

TFT_eSPI tft = TFT_eSPI();

// --- FUNGSI UNTUK MENGGAMBAR SETIAP LAYAR ---

void drawRidingScreen() {
  tft.fillScreen(TFT_BLACK);

  // --- Jam & Tanggal ---
  tft.loadFont("Goldman-Bold-20.vlw"); // Ganti dengan nama font tanggalmu
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(TC_DATUM); // TC = Top Center
  tft.drawString("23 : 59", 120, 20);
  tft.loadFont("Goldman-Regular-14.vlw"); // Ganti dengan nama font tanggalmu
  tft.drawString("24 September 2025", 120, 30);

  // --- Angka Kecepatan ---
  tft.loadFont("EurostileNumbExtBla-Italic.vlw"); // Ganti dengan nama font speedometermu
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(MC_DATUM); // MC = Middle Center
  int randomSpeed = random(0, 141);
  tft.drawString(String(randomSpeed), 120, 110);
  
  // --- Simbol km/h (BARU) ---
  // Menggambar dari array C++ di assets.h
  // Gunakan warna transparan hitam jika latar PNG-mu hitam
  tft.pushImage(180, 115, KMH_SYMBOL_WIDTH, KMH_SYMBOL_HEIGHT, kmh_symbol, TFT_BLACK);

  // // --- Indikator Gear ---
  // int activeGear = random(0, 5); // 0=N, 1=1, dst.
  // String gears[] = {"N", "1", "2", "3", "4"};
  // int xPos[] = {85, 120, 155, 190, 225}; // Atur posisi X untuk setiap gear
  
  // for(int i = 0; i < 5; i++) {
  //   if (i == activeGear) {
  //     tft.loadFont("Eurostile-Bold-Oblique-48"); // Font besar untuk gear aktif
  //     tft.setTextColor(TFT_RED, TFT_BLACK);
  //   } else {
  //     tft.loadFont("Eurostile-Medium-24"); // Font kecil untuk gear non-aktif
  //     tft.setTextColor(TFT_WHITE, TFT_BLACK);
  //   }
  //   tft.setTextDatum(MC_DATUM);
  //   tft.drawString(gears[i], xPos[i], 180);
  // }

  // --- Fuel Bar (BARU - Menggunakan Dimensi Individual) ---
  int fuelLevel = random(0, 8); // 0 sampai 7 bar aktif
  int currentX = 29; // Posisi X awal untuk bar pertama

  for (int i = 0; i < 7; i++) {
    int barWidth = fuelBarWidths[i];
    int barHeight = fuelBarHeights[i];
    if (i < fuelLevel) {
      // Jika bar aktif, gambar dari array
      tft.pushImage(currentX, 210, barWidth, barHeight, fuelBars[i], TFT_BLACK); // Atur Y & warna transparan
    } else {
      // Jika bar tidak aktif, gambar kotak abu-abu redup
      tft.fillRect(currentX, 210, barWidth, barHeight, TFT_DARKGREY);
    }
    // Geser posisi X untuk segmen berikutnya + spasi 2 piksel
    currentX += barWidth + 2; 
  }
}

void drawTripScreen() {
  tft.fillScreen(TFT_BLACK);

  // --- Judul ---
  tft.loadFont("Goldman-Bold-20.vlw");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.drawString("Trip", 120, 20);
  tft.drawString("Computer", 120, 26);

  // --- Trip A/B ---
  tft.loadFont("Eurostile-Medium-20.vlw");
  String tripType = (random(0,2) == 0) ? "TRIP A" : "TRIP B";
  tft.drawString("<< " + tripType + " >>", 120, 60);

  // --- Jarak Tempuh ---
  tft.loadFont("Eurostile-Bold-Oblique-48.vlw");
  float tripDist = random(0, 9999) / 10.0;
  tft.drawString(String(tripDist, 1) + " km", 120, 110);

  // --- Waktu & Rata2 Kecepatan ---
  tft.loadFont("Eurostile-Medium-24.vlw");
  tft.setTextDatum(TL_DATUM); // TL = Top Left
  int h = random(0,10);
  int m = random(0,60);
  int s = random(0,60);
  char timeBuffer[10];
  sprintf(timeBuffer, "%02d:%02d:%02d", h, m, s);
  tft.drawString(timeBuffer, 40, 180);
  
  tft.setTextDatum(TR_DATUM); // TR = Top Right
  int avgSpeed = random(30, 80);
  tft.drawString(String(avgSpeed) + " km/h", 200, 180);
}


void drawDiagnosticScreen() {
  tft.fillScreen(TFT_BLACK);

  // --- Judul ---
  tft.loadFont("Goldman-Bold-20.vlw");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.drawString("Diagnostic", 120, 20);

  // --- Voltase Aki ---
  tft.loadFont("Eurostile-Bold-Oblique-48.vlw");
  float voltage = 115 + random(0, 26); // antara 11.5 dan 14.0
  voltage /= 10.0;
  tft.drawString(String(voltage, 1) + " V", 120, 80);

  // --- Speed Max & RPM Max ---
  tft.loadFont("Eurostile-Medium-20.vlw");
  tft.setTextDatum(TC_DATUM);
  int maxSpeed = random(80, 141);
  int maxRpm = random(7000, 12001);
  tft.drawString("Speed Max   RPM Max", 120, 150);
  
  tft.loadFont("Eurostile-Medium-24.vlw");
  tft.setTextDatum(TR_DATUM);
  tft.drawString(String(maxSpeed), 110, 180);
  
  tft.setTextDatum(TL_DATUM);
  tft.drawString(String(maxRpm), 130, 180);
}

// =======================================================
//                  FUNGSI SETUP & LOOP
// =======================================================
void setup() {
  tft.init();
  tft.setRotation(0);
  
  // Inisialisasi sistem file LittleFS
  if(!LittleFS.begin(true)){ 
    Serial.println("Gagal memulai LittleFS!");
    return;
  }
  fs::File file1 = LittleFS.open("/Eurostile-Bold-16.vlw", "r");
  fs::File file2 = LittleFS.open("/Eurostile-Bold-Oblique-48.vlw", "r");
  fs::File file3 = LittleFS.open("/Eurostile-Medium-20.vlw", "r");
  fs::File file4 = LittleFS.open("/Eurostile-Medium-24.vlw", "r");
  fs::File file5 = LittleFS.open("/EurostileNumbExtBla-Italic.vlw", "r");
  fs::File file6 = LittleFS.open("/Formula1-Regular-48.vlw", "r");
  fs::File file7 = LittleFS.open("/Goldman-Bold-20.vlw", "r");
  fs::File file8 = LittleFS.open("/Goldman-Regular-14.vlw", "r");
  
  // Mengatur byte swap sekali saja di setup jika gambarmu BGR
  tft.setSwapBytes(true);
}

void loop() {
  // Tampilkan setiap layar selama 5 detik
  drawRidingScreen();
  delay(5000);

  drawTripScreen();
  delay(5000);

  drawDiagnosticScreen();
  delay(5000);
}