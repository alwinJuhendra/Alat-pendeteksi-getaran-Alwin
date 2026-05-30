/*
  MPU6050 Dual Sensor - Optimized for Arduino Uno/Nano (FIXED)
  
  FIX: Proper interpolation while staying memory safe
*/

#include "I2Cdev.h"
#include "MPU6050.h"
#include <math.h>

const char TITLE[] PROGMEM = "MPU6050 Dual Sensor - Fixed v4.2";

// Sensor instances
MPU6050 mpu1(0x68);
MPU6050 mpu2(0x69);

// Configuration
const uint8_t ACCEL_RANGE = 2;
const uint16_t BUFFER_SIZE = 50;
const uint16_t SAMPLE_RATE_MS = 20;
const float DISPLAY_MULTIPLIER = 10.0f;

// Thresholds
const float THRESHOLD_STATIONARY = 0.05f;
const float THRESHOLD_VERY_LOW = 0.10f;
const float THRESHOLD_LOW = 0.20f;
const float THRESHOLD_LOW_MEDIUM = 0.40f;
const float THRESHOLD_MEDIUM = 1.00f;
const float THRESHOLD_MEDIUM_HIGH = 2.00f;
const float THRESHOLD_HIGH = 5.00f;
const float THRESHOLD_CRITICAL = 10.00f;

float accelResolution = 0.0f;

// Buffers optimized for UNO
uint8_t accelBuffer1[BUFFER_SIZE];
uint8_t accelBuffer2[BUFFER_SIZE];
uint16_t bufferIndex = 0;
bool bufferFull = false;

int16_t raw1Ax, raw1Ay, raw1Az, raw1Gx, raw1Gy, raw1Gz;
int16_t raw2Ax, raw2Ay, raw2Az, raw2Gx, raw2Gy, raw2Gz;

// Calibration
float calibrationOffset1 = 0.0f;
float calibrationOffset2 = 0.0f;
uint8_t resetMode = 255;
bool offsetApplied = false;

struct VibrationMetrics {
  float vibrationLevel;     // ✓ CHANGED BACK TO FLOAT for accuracy
  uint8_t statusCode;
  float displayLevel;
};

void setup() {
  Wire.begin();
  Serial.begin(115200);
  delay(100);

  printProgmem(F("\n╔════════════════════════════════════════╗\n"));
  printProgmem(F("║  MPU6050 Dual Sensor - FIXED v4.2      ║\n"));
  printProgmem(F("╚════════════════════════════════════════╝\n\n"));

  mpu1.initialize();
  if (!mpu1.testConnection()) {
    printProgmem(F("X Sensor 1 FAILED!\n"));
    while (1);
  }
  printProgmem(F("o Sensor 1 OK (0x68)\n"));

  mpu2.initialize();
  if (!mpu2.testConnection()) {
    printProgmem(F("X Sensor 2 FAILED!\n"));
    while (1);
  }
  printProgmem(F("o Sensor 2 OK (0x69)\n\n"));

  mpu1.setFullScaleAccelRange(ACCEL_RANGE);
  mpu2.setFullScaleAccelRange(ACCEL_RANGE);
  
  accelResolution = mpu1.get_acce_resolution();

  for (uint16_t i = 0; i < BUFFER_SIZE; i++) {
    accelBuffer1[i] = 0;
    accelBuffer2[i] = 0;
  }

  pinMode(LED_BUILTIN, OUTPUT);
  
  printCommands();
  delay(1000);
  printProgmem(F("\nStarting measurements...\n\n"));
}

void loop() {
  static unsigned long lastSampleTime = 0;
  unsigned long currentTime = millis();

  if (Serial.available()) {
    processSerialCommand();
  }

  if (currentTime - lastSampleTime >= SAMPLE_RATE_MS) {
    lastSampleTime = currentTime;
    
    // Read Sensor 1
    mpu1.getMotion6(&raw1Ax, &raw1Ay, &raw1Az, &raw1Gx, &raw1Gy, &raw1Gz);
    float totalAccel1 = sqrt(
      pow(raw1Ax * accelResolution, 2) + 
      pow(raw1Ay * accelResolution, 2) + 
      pow(raw1Az * accelResolution, 2)
    );

    // Read Sensor 2
    mpu2.getMotion6(&raw2Ax, &raw2Ay, &raw2Az, &raw2Gx, &raw2Gy, &raw2Gz);
    float totalAccel2 = sqrt(
      pow(raw2Ax * accelResolution, 2) + 
      pow(raw2Ay * accelResolution, 2) + 
      pow(raw2Az * accelResolution, 2)
    );

    // ✓ FIXED: Store actual accelerations (will be averaged in calculateMetrics)
    accelBuffer1[bufferIndex] = (uint8_t)constrain(totalAccel1 * 25.5f, 0, 255);
    accelBuffer2[bufferIndex] = (uint8_t)constrain(totalAccel2 * 25.5f, 0, 255);
    
    bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;
    
    if (bufferIndex == 0) {
      bufferFull = true;
    }
    
    if (bufferFull) {
      VibrationMetrics vib1 = calculateMetrics(accelBuffer1, calibrationOffset1);
      VibrationMetrics vib2 = calculateMetrics(accelBuffer2, calibrationOffset2);
      
      // Output for Serial Plotter
      Serial.print(vib1.displayLevel, 1);
      Serial.print(",");
      Serial.println(vib2.displayLevel, 1);
      
      updateLED(vib1, vib2);
    }
  }
}

void printProgmem(const __FlashStringHelper* str) {
  Serial.print(str);
}

void processSerialCommand() {
  char cmd = Serial.read();
  
  if (cmd == 'R' || cmd == 'r') {
    delay(50);
    
    if (Serial.available()) {
      char digit = Serial.read();
      if (digit == '1') {
        customResetWithPrecision(1);
        return;
      } else if (digit == '2') {
        customResetWithPrecision(2);
        return;
      }
    }
    customResetWithPrecision(0);
  }
  else if (cmd == 'S' || cmd == 's') {
    showCalibration();
  }
  else if (cmd == 'C' || cmd == 'c') {
    clearCalibration();
  }
}

void customResetWithPrecision(uint8_t precision) {
  if (!bufferFull) {
    printProgmem(F("Waiting for data...\n"));
    return;
  }
  
  VibrationMetrics vib1 = calculateMetrics(accelBuffer1, 0.0f);
  VibrationMetrics vib2 = calculateMetrics(accelBuffer2, 0.0f);
  
  float offset1 = extractWithPrecision(vib1.vibrationLevel, precision);
  float offset2 = extractWithPrecision(vib2.vibrationLevel, precision);
  
  calibrationOffset1 = offset1;
  calibrationOffset2 = offset2;
  resetMode = precision;
  offsetApplied = true;
  
  printProgmem(F("\n╔════════════════════════════════════════╗\n"));
  printProgmem(F("║  CUSTOM RESET MODE R"));
  if (precision > 0) Serial.print(precision);
  printProgmem(F(" APPLIED      ║\n"));
  printProgmem(F("╠════════════════════════════════════════╣\n"));
  
  printProgmem(F("║ Sensor 1 - Offset: "));
  printFloatFormatted(offset1, precision);
  printProgmem(F("           ║\n"));
  
  printProgmem(F("║ Sensor 2 - Offset: "));
  printFloatFormatted(offset2, precision);
  printProgmem(F("           ║\n"));
  
  printProgmem(F("╚════════════════════════════════════════╝\n\n"));
}

float extractWithPrecision(float value, uint8_t precision) {
  if (precision == 0) {
    return (float)((int)value);
  } 
  else if (precision == 1) {
    return floor(value * 10.0f) / 10.0f;
  }
  else if (precision == 2) {
    return floor(value * 100.0f) / 100.0f;
  }
  return value;
}

void printFloatFormatted(float value, uint8_t precision) {
  if (precision == 0) {
    Serial.print((int)value);
    Serial.print(".00");
  } 
  else if (precision == 1) {
    int intPart = (int)value;
    int decPart = (int)((value - intPart) * 10);
    Serial.print(intPart);
    Serial.print(".");
    Serial.print(decPart);
    Serial.print("0");
  }
  else if (precision == 2) {
    Serial.print(value, 2);
  }
}

void showCalibration() {
  printProgmem(F("\n╔════════════════════════════════════════╗\n"));
  printProgmem(F("║     CALIBRATION STATUS                ║\n"));
  printProgmem(F("╠════════════════════════════════════════╣\n"));
  
  if (offsetApplied) {
    printProgmem(F("║ Mode: R"));
    if (resetMode > 0) Serial.print(resetMode);
    printProgmem(F(" ACTIVE                 ║\n"));
    
    printProgmem(F("║ Sensor 1: "));
    printFloatFormatted(calibrationOffset1, resetMode);
    printProgmem(F("              ║\n"));
    
    printProgmem(F("║ Sensor 2: "));
    printFloatFormatted(calibrationOffset2, resetMode);
    printProgmem(F("              ║\n"));
  } else {
    printProgmem(F("║ Status: NO RESET ACTIVE               ║\n"));
  }
  
  printProgmem(F("╚════════════════════════════════════════╝\n\n"));
}

void clearCalibration() {
  calibrationOffset1 = 0.0f;
  calibrationOffset2 = 0.0f;
  resetMode = 255;
  offsetApplied = false;
  
  printProgmem(F("\nCalibration cleared!\n\n"));
}

// ✓ FIXED FUNCTION: Proper interpolation with memory safety
VibrationMetrics calculateMetrics(uint8_t* buffer, float offset) {
  VibrationMetrics data = {0};
  uint32_t sumSquares = 0;
  
  // Calculate RMS from quantized values
  for (uint16_t i = 0; i < BUFFER_SIZE; i++) {
    uint32_t val = buffer[i];
    sumSquares += val * val;
  }
  
  float rmsAccel = sqrt((float)sumSquares / BUFFER_SIZE) / 25.5f;
  
  // ✓ FIXED: Proper mapping with linear interpolation
  float vibrationLevel = 0.0f;
  
  if (rmsAccel < THRESHOLD_STATIONARY) {
    data.statusCode = 0;
    vibrationLevel = 0.0f;
  } 
  else if (rmsAccel < THRESHOLD_VERY_LOW) {
    data.statusCode = 1;
    vibrationLevel = mapLevel(rmsAccel, THRESHOLD_STATIONARY, THRESHOLD_VERY_LOW, 0.0f, 5.0f);
  }
  else if (rmsAccel < THRESHOLD_LOW) {
    data.statusCode = 2;
    vibrationLevel = mapLevel(rmsAccel, THRESHOLD_VERY_LOW, THRESHOLD_LOW, 5.0f, 15.0f);
  }
  else if (rmsAccel < THRESHOLD_LOW_MEDIUM) {
    data.statusCode = 3;
    vibrationLevel = mapLevel(rmsAccel, THRESHOLD_LOW, THRESHOLD_LOW_MEDIUM, 15.0f, 40.0f);
  }
  else if (rmsAccel < THRESHOLD_MEDIUM) {
    data.statusCode = 4;
    vibrationLevel = mapLevel(rmsAccel, THRESHOLD_LOW_MEDIUM, THRESHOLD_MEDIUM, 40.0f, 50.0f);
  }
  else if (rmsAccel < THRESHOLD_MEDIUM_HIGH) {
    data.statusCode = 5;
    vibrationLevel = mapLevel(rmsAccel, THRESHOLD_MEDIUM, THRESHOLD_MEDIUM_HIGH, 50.0f, 70.0f);
  }
  else if (rmsAccel < THRESHOLD_HIGH) {
    data.statusCode = 6;
    vibrationLevel = mapLevel(rmsAccel, THRESHOLD_MEDIUM_HIGH, THRESHOLD_HIGH, 70.0f, 90.0f);
  }
  else if (rmsAccel < THRESHOLD_CRITICAL) {
    data.statusCode = 7;
    vibrationLevel = mapLevel(rmsAccel, THRESHOLD_HIGH, THRESHOLD_CRITICAL, 90.0f, 100.0f);
  }
  else {
    data.statusCode = 8;
    vibrationLevel = 100.0f;
  }
  
  // Clamp values
  if (vibrationLevel > 100.0f) vibrationLevel = 100.0f;
  if (vibrationLevel < 0.0f) vibrationLevel = 0.0f;
  
  data.vibrationLevel = vibrationLevel;
  
  // Apply calibration offset
  float calibratedLevel = vibrationLevel - offset;
  
  if (calibratedLevel < 0.0f) calibratedLevel = 0.0f;
  if (calibratedLevel > 100.0f) calibratedLevel = 100.0f;
  
  // Apply display multiplier
  data.displayLevel = calibratedLevel * DISPLAY_MULTIPLIER;
  
  return data;
}

// ✓ Linear interpolation function
float mapLevel(float value, float inMin, float inMax, float outMin, float outMax) {
  return (value - inMin) / (inMax - inMin) * (outMax - outMin) + outMin;
}

void updateLED(const VibrationMetrics& vib1, const VibrationMetrics& vib2) {
  static unsigned long lastBlink = 0;
  unsigned long currentTime = millis();
  
  uint8_t maxStatus = (vib1.statusCode > vib2.statusCode) ? 
                      vib1.statusCode : vib2.statusCode;
  
  uint16_t blinkInterval = 3000;
  
  switch(maxStatus) {
    case 0: blinkInterval = 3000; break;
    case 1: blinkInterval = 2000; break;
    case 2: blinkInterval = 1500; break;
    case 3: blinkInterval = 1000; break;
    case 4: blinkInterval = 750; break;
    case 5: blinkInterval = 500; break;
    case 6: blinkInterval = 250; break;
    case 7: blinkInterval = 150; break;
    case 8: blinkInterval = 50; break;
  }
  
  if (currentTime - lastBlink >= blinkInterval) {
    lastBlink = currentTime;
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  }
}

void printCommands() {
  printProgmem(F("╔════════════════════════════════════════╗\n"));
  printProgmem(F("║    AVAILABLE COMMANDS (115200 baud)    ║\n"));
  printProgmem(F("╠════════════════════════════════════════╣\n"));
  printProgmem(F("║ R   - Reset (Integer only)             ║\n"));
  printProgmem(F("║ R1  - Reset (1 decimal)                ║\n"));
  printProgmem(F("║ R2  - Reset (2 decimals)               ║\n"));
  printProgmem(F("║ S   - Show calibration status          ║\n"));
  printProgmem(F("║ C   - Clear calibration                ║\n"));
  printProgmem(F("╚════════════════════════════════════════╝\n"));
}
