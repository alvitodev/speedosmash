// --- Variabel aset (gambar, font, kanvas) ---
PImage bgLayarRiding, fuelBarNonaktif;
PImage[] fuelBarsAktif = new PImage[7];
PImage bgTripComputer, bgDiagnostic;
PFont fontJam, fontTanggal, fontSpeedo, fontGearAktif, fontGearNonaktif, fontTripAB, fontDiagnTrip, fontTrip, fontDiagTitle, fontDiagVal;  
PGraphics gearCanvas;
// Koordinat untuk 7 segmen fuel bar: {x, y}
int fuelBarPositions[][] = {
  {30, 199},
  {48, 214},
  {75, 229},
  {106, 236},
  {138, 229},
  {167, 214},
  {192, 200}
};

float animSpeed = 0.02; // makin kecil makin lambat

// --- Variabel animasi gear dan layar ---
String gears[] = {"N", "1", "2", "3", "4"};
int currentGear = 0;
int previousGear = 0;
float animProgress = 1.0; // progress animasi (0.0 -> 1.0)
int animDirection = 0;    // -1 turun, 1 naik
int currentScreen = 0;    // 0 = Riding, 1 = Trip, 2 = Diagnostic
int speed = 0; 
int fuelLevel = 0; 

// Trip data
String tripType = "TRIP A";
int tripDist = 0;
int tripHour = 0, tripMin = 0, tripSec = 0;
int avgSpeed = 0;

// Diagnostic data
float voltage = 12.0;
int maxSpeed = 0;
int maxRpm = 0;


// =======================================================
// SETUP (dijalankan sekali)
// =======================================================
void setup() {
  size(240, 240);
  smooth(16);

  // Kanvas/sprite untuk area gear
  gearCanvas = createGraphics(width, 80);

  // Muat semua aset dari folder "data"
  bgLayarRiding = loadImage("LayarRidingBackground.png");
  
  // Muat tiap fuelbar
  for (int i = 0; i < 7; i++) {
    fuelBarsAktif[i] = loadImage("FuelBar" + (i + 1) + ".png");
  }
  fuelBarNonaktif = loadImage("FuelBarNonaktif.png");
  bgTripComputer = loadImage("TripComputerBackground.png");
  bgDiagnostic = loadImage("DiagnosticBackground.png");
  
  // Muat font
  fontJam = createFont("Goldman-Bold.ttf", 20);
  fontTanggal = createFont("Goldman-Regular.ttf", 14);
  fontSpeedo = createFont("EurostileNumbExtBla-Italic.otf", 115);
  fontDiagnTrip = createFont("fonnts.com-Eurostile_Bold_Oblique.otf", 48);
  fontDiagVal = createFont("fonnts.com-Eurostile_Medium.otf", 24);
  fontTripAB = createFont("fonnts.com-Eurostile_Medium.otf", 20);
  fontGearAktif = createFont("High Speed.otf", 64);
  fontGearNonaktif = createFont("High Speed.otf", 20);
  fontTrip = createFont("Microgramma Trek Regular.ttf", 24);
}


// Ganti layar berdasarkan nilai currentScreen
void draw() {
  updateData();
  switch(currentScreen) {
    case 0:
      drawRidingScreen();
      break;
    case 1:
      drawTripScreen();
      break;
    case 2:
      drawDiagnosticScreen();
      break;
  }
}
void updateData() {
  // Simulasi speed (0–99 naik turun sinusoidal)
  speed = int(map(sin(frameCount * 0.02), -1, 1, 0, 99));

  // Simulasi fuel (0–7 naik turun cos)
  fuelLevel = int(map(cos(frameCount * 0.01), -1, 1, 0, 8));

  // --- Gear sensor simulasi ---
  int gearFromSensor = (frameCount / 180) % gears.length; 
  if (gearFromSensor != currentGear) {
    previousGear = currentGear;
    currentGear = gearFromSensor;
    animProgress = 0.0;
    animDirection = (currentGear > previousGear) ? 1 : -1;
  }
  if (animProgress < 1.0) {
    animProgress += animSpeed;
  } else {
    animProgress = 1.0;
    animDirection = 0;
  }

  // --- Trip Computer simulasi ---
  tripType = ((frameCount / 180) % 2 == 0) ? "TRIP A" : "TRIP B";
  tripDist = 212; // km
  tripHour = 3;
  tripMin = 21;
  tripSec = (frameCount / 2) % 60; // biar dinamis
  avgSpeed = 42;

  // --- Diagnostic simulasi ---
  voltage = 12.2 + sin(frameCount * 0.01) * 0.3;
  maxSpeed = 102;
  maxRpm = 9212;
}


// Ganti layar saat mouse diklik
void mousePressed() {
  currentScreen++;
  if (currentScreen > 2) {
    currentScreen = 0;
  }
}


// =======================================================
// Layar Riding (utama)
// =======================================================
void drawRidingScreen() {

  // Pastikan fuelLevel tidak melebihi indeks array
  if (fuelLevel > 7) fuelLevel = 7; 

  // Update progress animasi dengan batas
  if (animProgress < 1.0) {
    animProgress += 0.05;
  } else {
    animProgress = 1.0;
    animDirection = 0;
  }
  float easedProgress = easeInOut(animProgress);

  // Gambar background dan elemen utama
  image(bgLayarRiding, 0, 0);
  drawDateTime();
  drawSpeedometer(speed);
  drawFuelBar(fuelLevel);

  // Gambar indikator gear dengan animasi
  int centerPosX = 120;
  int sideSpacing = 50;

  // Gambar pita gear non-aktif di samping (bergerak)
  drawSideGears(previousGear, currentGear, 125, sideSpacing, easedProgress, animDirection);

  // Terapkan masking area "jendela" untuk gear aktif
  int centerAreaWidth = 150;
  int yPos = 175;
  int areaHeight = 20;
  int centerStartX = (width / 2) - (centerAreaWidth / 2);
  int centerEndX = (width / 2) + (centerAreaWidth / 2);

  // Salin background untuk menutup sisi kiri dan kanan jendela
  copy(bgLayarRiding, 0, yPos, centerStartX, areaHeight, 0, yPos, centerStartX, areaHeight);
  copy(bgLayarRiding, centerEndX, yPos, width - centerEndX, areaHeight, centerEndX, yPos, width - centerEndX, areaHeight);

  // Bersihkan area tengah dengan bentuk jajar genjang
  clearCenterArea(centerPosX + 3, 185, 65, 25, 5);

  // Gambar animasi gear aktif di jendela
  drawCenterGearAnimation(previousGear, currentGear, centerPosX, easedProgress, animDirection);
}


// =======================================================
// Fungsi gambar modular (tanggal, speedo, fuel)
// =======================================================
void clearCenterArea(float centerX, float yPos, float w, float h, float skew) {
  fill(48, 46, 46);
  noStroke();

  // Jajar genjang sebagai background area gear aktif
  quad(centerX - w/2 + skew, yPos - h/2,
       centerX + w/2 + skew, yPos - h/2,
       centerX + w/2 - skew, yPos + h/2,
       centerX - w/2 - skew, yPos + h/2);
}


void drawDateTime() {
  textAlign(CENTER, CENTER);

  textFont(fontJam);
  fill(255);
  text("23 : 59", 120, 18);

  textFont(fontTanggal);
  text("24 September 2025", 120, 37);
}


void drawSpeedometer(int currentSpeed) {
  textAlign(CENTER, CENTER);
  textFont(fontSpeedo);
  fill(230);
  text("" + currentSpeed, 120, 115);
}


void drawFuelBar(int level) {
  // Gambar segmen-segmen fuel aktif sesuai level
  for (int i = 0; i < level; i++) {
    int x = fuelBarPositions[i][0];
    int y = fuelBarPositions[i][1];
    image(fuelBarsAktif[i], x, y);
  }
}


// =======================================================
// Layar Trip dan Diagnostic
// =======================================================
void drawTripScreen() {
  image(bgTripComputer, 0, 0);

  // Gambar teks
  textFont(fontTripAB);
  if (tripType.equals("TRIP B")) {
    fill(26, 26, 26);
    rect(86, 58, 65, 20);
  };
  fill(255);
  textAlign(CENTER, CENTER);
  text(tripType, 120, 70);

  textFont(fontDiagnTrip);
  text(String.format("%d km", tripDist), 120, 115);

  textFont(fontTrip);
  textAlign(RIGHT, CENTER);
  text(String.format("%02d:%02d:%02d", tripHour, tripMin, tripSec), 110, 168);

  textAlign(LEFT, CENTER);
  text(String.format("%d km/h", avgSpeed), 132, 167);
}


void drawDiagnosticScreen() {
  image(bgDiagnostic, 0, 0);
  // Gambar teks diagnostic
  textFont(fontDiagnTrip);
  fill(255);
  textAlign(CENTER, CENTER);
  text(String.format("%.1f V", (float)voltage), 125, 100);

  textFont(fontDiagVal);
  textAlign(RIGHT, CENTER);
  text(String.format("%d kmh", maxSpeed), 122, 183);

  textAlign(LEFT, CENTER);
  text(String.format("%d", maxRpm), 143, 185);
}


// =======================================================
// Fungsi animasi gear (samping dan tengah)
// =======================================================
void drawSideGears(int prevGear, int currGear, int centerX, int spacing, float progress, int direction) {
  textFont(fontGearNonaktif);
  fill(128);
  textAlign(CENTER, CENTER);
  int yPos = 185;

  if (progress < 1.0) {
    // Gear lama geser keluar
    if (prevGear > 0) {
      float oldLeftX = centerX - spacing - (progress * spacing * direction);
      text(gears[prevGear-1], oldLeftX, yPos);
    }
    if (prevGear < 4) {
      float oldRightX = centerX + spacing - (progress * spacing * direction);
      text(gears[prevGear+1], oldRightX, yPos);
    }

    // Gear baru geser masuk
    if (currGear > 0) {
      float newLeftX = centerX - spacing + ((1-progress) * spacing * direction);
      text(gears[currGear-1], newLeftX, yPos);
    }
    if (currGear < 4) {
      float newRightX = centerX + spacing + ((1-progress) * spacing * direction);
      text(gears[currGear+1], newRightX, yPos);
    }

  } else {
    // Setelah animasi selesai
    if (currGear > 0) text(gears[currGear-1], centerX - spacing, yPos);
    if (currGear < 4) text(gears[currGear+1], centerX + spacing, yPos);
  }
}


void drawCenterGearAnimation(int oldGear, int newGear, int centerX, float progress, int direction) {
  int yPos = 200;

  // Gear lama: keluar (mengecil + geser + naik)
  if (progress < 1.0) {
    float oldGearProgress = 1.0 - progress;
    float oldX = centerX - (progress * 40 * direction);
    float oldY = yPos - (progress * 16);
    float oldSize = lerp(64, 24, progress);

    color strokeColorOld = (oldGear == 0) ? color(0, 255, 0) : color(200, 45, 45);
    color fillColorOld = (oldGear == 0) ? color(0, 30, 0) : color(10, 0, 0);

    textFont(fontGearAktif, oldSize);
    fill(strokeColorOld, 255 * oldGearProgress);

    // Stroke tebal dengan beberapa cetak ulang
    text(gears[oldGear], oldX+2, oldY+2); text(gears[oldGear], oldX-2, oldY-2);
    text(gears[oldGear], oldX+2, oldY-2); text(gears[oldGear], oldX-2, oldY+2);
    text(gears[oldGear], oldX+2, oldY);   text(gears[oldGear], oldX, oldY+2);
    text(gears[oldGear], oldX-2, oldY);   text(gears[oldGear], oldX, oldY-2);

    fill(fillColorOld, 200 * oldGearProgress);
    text(gears[oldGear], oldX, oldY);
  }

  // Gear baru: masuk (membesar + geser + turun)
  float newX = centerX + ((1.0 - progress) * 40 * direction);
  float newY = yPos - ((1.0 - progress) * 16);
  float newSize = lerp(24, 64, progress);

  color strokeColorNew = (newGear == 0) ? color(0, 255, 0) : color(200, 45, 45);
  color fillColorNew = (newGear == 0) ? color(0, 30, 0) : color(10, 0, 0);

  textFont(fontGearAktif, newSize);
  fill(strokeColorNew, 255 * progress);

  // Stroke tebal dengan beberapa cetak ulang
  text(gears[newGear], newX+2, newY+2); text(gears[newGear], newX-2, newY-2);
  text(gears[newGear], newX+2, newY-2); text(gears[newGear], newX-2, newY+2);
  text(gears[newGear], newX+2, newY);   text(gears[newGear], newX, newY+2);
  text(gears[newGear], newX-2, newY);   text(gears[newGear], newX, newY-2);

  fill(fillColorNew, 200 * progress);
  text(gears[newGear], newX, newY);
}


// =======================================================
// Utility easing (tanpa pow)
// =======================================================
float easeInOut(float t) {
  if (t < 0.5) {
    return 4.0 * t * t * t;
  } else {
    float u = -2.0 * t + 2.0;
    return 1.0 - (u * u * u) / 2.0;
  }
}
