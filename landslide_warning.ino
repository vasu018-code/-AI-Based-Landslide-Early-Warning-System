#include <Wire.h>
#include <math.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- Pins ----------
#define SOIL_PIN   34
#define RAIN_PIN   35
#define BUZZER_PIN 25
#define LED_PIN    26

#define MPU_SDA  21
#define MPU_SCL  22
#define MPU_ADDR 0x68

#define OLED_SDA 18
#define OLED_SCL 19
Adafruit_SSD1306 display(128, 64, &Wire1, -1);

// ---------- Calibration ----------
const int SOIL_DRY = 3200;
const int SOIL_WET = 1400;
const int RAIN_DRY = 4095;
const int RAIN_WET = 1500;

// ---------- Warning rules ----------
const int SOIL_WARN = 60;
const int RAIN_WARN = 30;
const float TILT_ALERT = 10.0;

// true = force WARNING on OLED to test display
const bool TEST_WARNING = false;

float basePitch = 0, baseRoll = 0;
bool mpuOk = false;
unsigned long lastBlink = 0;
bool blinkState = false;

int readAvg(int pin) {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(pin);
    delay(2);
  }
  return sum / 10;
}

int toPercent(int raw, int dry, int wet) {
  int p = map(raw, dry, wet, 0, 100);
  return constrain(p, 0, 100);
}

bool readTilt(float &pitch, float &roll) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom((uint16_t)MPU_ADDR, (uint8_t)6, (bool)true) != 6) {
    return false;
  }

  int16_t ax = (Wire.read() << 8) | Wire.read();
  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();

  float x = ax / 16384.0;
  float y = ay / 16384.0;
  float z = az / 16384.0;

  pitch = atan2(x, sqrt(y * y + z * z)) * 180.0 / PI;
  roll = atan2(y, sqrt(x * x + z * z)) * 180.0 / PI;

  return true;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(MPU_SDA, MPU_SCL);
  Wire1.begin(OLED_SDA, OLED_SCL);

  // Wake up MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");

    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.println("Landslide Monitor");
  display.println("Calibrating tilt...");
  display.println("Keep board still");
  display.display();

  delay(2000);

  float p, r;

  if (readTilt(p, r)) {
    basePitch = p;
    baseRoll = r;
    mpuOk = true;
  } else {
    Serial.println("MPU6050 not found");
  }
}

void loop() {
  int soilRaw = readAvg(SOIL_PIN);
  int rainRaw = readAvg(RAIN_PIN);

  int soil = toPercent(soilRaw, SOIL_DRY, SOIL_WET);
  int rain = toPercent(rainRaw, RAIN_DRY, RAIN_WET);

  float pitch = 0, roll = 0, tilt = 0;

  if (mpuOk && readTilt(pitch, roll)) {
    float dp = fabs(pitch - basePitch);
    float dr = fabs(roll - baseRoll);

    tilt = (dp > dr) ? dp : dr;
  }

  // 2 = warning, 1 = watch, 0 = safe
  int level = 0;

  if ((soil >= SOIL_WARN && rain >= RAIN_WARN) ||
      tilt >= TILT_ALERT || TEST_WARNING) {
    level = 2;
  } else if (soil >= 40 || rain >= 20 || tilt >= 5) {
    level = 1;
  }

  // ---------- OLED ----------
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.print("Soil: ");
  display.print(soil);
  display.println("%");

  display.print("Rain: ");
  display.print(rain);
  display.println("%");

  display.print("Tilt: ");

  if (mpuOk) {
    display.print(tilt, 1);
    display.println(" deg");
  } else {
    display.println("N/A");
  }

  display.setTextSize(2);
  display.setCursor(0, 30);

  if (level == 2) {
    display.println("LANDSLIDE");
    display.println("WARNING!");
  } else if (level == 1) {
    display.println("WATCH");
  } else {
    display.println("SAFE");
  }

  display.display();

  // ---------- Buzzer and LED ----------
  if (level == 2) {
    if (millis() - lastBlink > 250) {
      lastBlink = millis();
      blinkState = !blinkState;

      digitalWrite(BUZZER_PIN, blinkState);
      digitalWrite(LED_PIN, blinkState);
    }
  } else if (level == 1) {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  // ---------- Serial ----------
  Serial.print("SoilRaw: ");
  Serial.print(soilRaw);

  Serial.print(" Soil: ");
  Serial.print(soil);
  Serial.print("% RainRaw: ");
  Serial.print(rainRaw);

  Serial.print(" Rain: ");
  Serial.print(rain);
  Serial.print("% Tilt: ");
  Serial.print(tilt, 1);

  Serial.print(" Level: ");
  Serial.println(level);

  delay(200);
}
