````markdown
# 🔧 Troubleshooting Guide

Panduan lengkap mengatasi berbagai error dan masalah yang mungkin terjadi.

---

## 🚨 ERROR: "Sensor 1 FAILED!" atau "Sensor 2 FAILED!"

### Gejala
```
✗ Sensor 1 FAILED!
(Program stuck/infinite loop)
```

### Penyebab Umum
1. ❌ Power supply 3.3V tidak stabil
2. ❌ Kabel I2C putus atau loose
3. ❌ I2C bus tidak pull-up dengan resistor
4. ❌ Level voltage mismatch (5V ke 3.3V sensor)
5. ❌ Sensor rusak/defective

### Solusi Step-by-Step

#### Step 1: Cek Power Supply
```
Equipment: Multimeter
Mode: DC Voltage

1. Set multimeter ke DC Voltage mode
2. Measure VCC pin sensor vs GND
3. Harus: 3.3V ± 0.2V (acceptable: 3.1V - 3.5V)

Hasil:
• Jika 0V → Power supply terputus
• Jika < 3.0V → Power supply underpowered
• Jika > 3.6V → Regulator error
• Jika berkisar 3.3V → OK, lanjut step 2
```

#### Step 2: Cek Ground Continuity
```
Equipment: Multimeter
Mode: Resistance/Ohm

1. Set multimeter ke Ohm mode
2. Disconnect power dari Arduino
3. Measure Arduino GND vs Sensor GND
4. Harus: 0Ω (atau sangat kecil < 0.5Ω)

Hasil:
• Jika > 1Ω → Ada break di kabel ground
• Jika open/infinity → Kabel putus
• Jika 0Ω → OK, lanjut step 3
```

#### Step 3: Cek I2C Kabel
```
Visual Inspection:

1. Cek SDA (A4) kabel:
   - Terhubung ke sensor
   - Terhubung ke pull-up resistor
   - Tidak ada korosi

2. Cek SCL (A5) kabel:
   - Terhubung ke sensor
   - Terhubung ke pull-up resistor
   - Tidak ada korosi

3. Cek koneksi di breadboard:
   - Tidak loose
   - Tidak ada bending tajam
```

#### Step 4: Cek Pull-Up Resistor
```
Equipment: Multimeter
Mode: Resistance/Ohm
Power: OFF

1. Set multimeter ke Ohm mode
2. Disconnect power
3. Measure A4 pin vs 5V rail → Harus: 4.7K ± 5%
4. Measure A5 pin vs 5V rail → Harus: 4.7K ± 5%

Hasil:
• Jika open → Resistor tidak terpasang
• Jika << 4.7K → Resistor rusak/short
• Jika >> 4.7K → Resistor salah (misalnya 47K)
• Jika 4.7K → OK, lanjut step 5
```

#### Step 5: I2C Scanner Test
```cpp
#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200);
  delay(100);
  Serial.println("Starting I2C Scan...");
}

void loop() {
  int count = 0;
  
  for (byte i = 1; i < 120; i++) {
    Wire.beginTransmission(i);
    byte error = Wire.endTransmission();
    
    if (error == 0) {
      count++;
      Serial.print("Found I2C device at 0x");
      if (i < 16) Serial.print("0");
      Serial.println(i, HEX);
    }
  }
  
  Serial.print("Total devices found: ");
  Serial.println(count);
  delay(5000);
}
```

**Expected Output:**
```
Starting I2C Scan...
Found I2C device at 0x68
Found I2C device at 0x69
Total devices found: 2
```

**Jika tidak ada yang ketemu:**
- Voltage problem (WIRING_GUIDE.md)
- Sensor rusak (ganti sensor)
- Arduino port rusak (ganti Arduino)

#### Step 6: Cek AD0 Pin Configuration
```
Equipment: Multimeter
Mode: DC Voltage
Power: ON

Sensor 1:
- AD0 pin vs GND → Harus: 0V (ground)
- Jika 3.3V → Address conflict, ubah AD0

Sensor 2:
- AD0 pin vs GND → Harus: 3.3V
- Jika 0V → Address conflict, ubah AD0
```

#### Step 7: Cek Level Shifter (Jika Ada)
```
Level Shifter Module:

1. Cek power input (5V side):
   - Multimeter: DC Voltage
   - Harus: 5V ± 0.2V

2. Cek power output (3.3V side):
   - Multimeter: DC Voltage
   - Harus: 3.3V ± 0.1V

3. Cek kabel I2C di output:
   - SDA, SCL terhubung ke sensor
   - Tidak ada floating pins
```

---

## 🚨 ERROR: "Not enough memory; data section exceeds..."

### Gejala
```
Compilation error: data section exceeds available space in board
Global variables use 286% of dynamic memory
```

### Penyebab
❌ Buffer size terlalu besar
❌ Terlalu banyak variabel global
❌ Strings disimpan di RAM bukan PROGMEM

### Solusi

**✓ GUNAKAN VERSI OPTIMIZED:**
```
File: MPU6050_Optimized_UnoNano_FIXED.ino
- Buffer size: 50 (optimal untuk Uno)
- Strings: PROGMEM (save RAM)
- Memory usage: ~59% (safe)
```

**Jika masih error:**
```cpp
// JANGAN tambah ini:
char buf[100];  // ❌ RAM intensive

// GUNAKAN ini:
const char msg[] PROGMEM = "Hello"; // ✓ Flash storage
printProgmem(F("Hello")); // ✓ Use F() macro
```

---

## 🚨 ERROR: Output Stuck di 75 atau Satu Nilai Tertentu

### Gejala
```
Serial Plotter menunjukkan:
75.0, 75.0, 75.0, 75.0, ...
(Tidak berubah)
```

### Penyebab
❌ Interpolation error (hardcoded values)
❌ Sensor tidak membaca data
❌ RMS calculation salah

### Solusi

**✓ Gunakan FIXED version:**
```
File: MPU6050_Optimized_UnoNano_FIXED.ino
- Sudah perbaiki interpolation logic
- Menggunakan mapLevel() function
- Output smooth dan responsive
```

**Jika masih stuck:**

1. Clear calibration:
```
Input: C
(Reset ke mode normal tanpa offset)
```

2. Tunggu buffer terisi:
```
- Program butuh ~1 detik untuk fill buffer
- Tunggu 5 detik setelah startup
- Gerakkan sensor untuk trigger data
```

3. Cek sensor aktif:
```
- Gerakkan sensor ke atas-bawah
- Output harus berubah
- Jika tidak berubah → Sensor tidak membaca
```

---

## 🚨 ERROR: Serial Monitor Tidak Menampilkan Apa-apa

### Gejala
```
Serial Monitor kosong
Tidak ada output sama sekali
```

### Penyebab
❌ Port COM salah
❌ Baud rate salah
❌ Program tidak berjalan (stuck)
❌ Arduino tidak terdeteksi

### Solusi

#### Step 1: Cek Port
```
Arduino IDE:
Tools → Port

Pastikan port yang dipilih benar:
- Windows: COMx (misalnya COM3, COM4)
- Mac: /dev/cu.usbserial-...
- Linux: /dev/ttyUSBx
```

#### Step 2: Cek Baud Rate
```
Serial Monitor:
Set baud rate: 115200

Harus sesuai dengan:
Serial.begin(115200);
```

#### Step 3: Cek Board Selection
```
Arduino IDE:
Tools → Board

Pilih: Arduino Uno (atau Nano)
```

#### Step 4: Manual Reset
```
1. Klik tombol RESET di Arduino
2. Serial Monitor refresh
3. Seharusnya tampil banner program
```

#### Step 5: Reupload Program
```
1. Ctrl+Shift+U (atau Sketch → Upload)
2. Tunggu compile & upload selesai
3. Tunggu 5 detik
4. Klik reset button
```

---

## 🚨 ERROR: I2C Bus Stuck / No Response

### Gejala
```
- I2C Scanner tidak ketemu device
- Program hang/freeze di mpu1.initialize()
- Serial monitor tidak print apapun
```

### Penyebab
❌ SDA/SCL stuck low
❌ Pull-up resistor terlalu kuat/lemah
❌ Bus conflict dengan device lain
❌ Power supply problem

### Solusi

#### Step 1: Cek Bus Voltage
```
Equipment: Multimeter
Mode: DC Voltage
Power: ON

1. Measure SDA vs GND → Harus: ~3.3V
2. Measure SCL vs GND → Harus: ~3.3V
3. Jika < 0.5V → Bus stuck low
4. Jika 5V → Voltage mismatch
```

#### Step 2: Reset I2C Bus Manually
```cpp
// Add ini di setup():
void resetI2CBus() {
  pinMode(A4, OUTPUT);
  pinMode(A5, OUTPUT);
  
  digitalWrite(A4, LOW);
  digitalWrite(A5, LOW);
  
  delay(100);
  
  digitalWrite(A4, HIGH);
  digitalWrite(A5, HIGH);
  
  delay(100);
  
  Wire.begin();
}
```

#### Step 3: Reduce I2C Speed
```cpp
// Di setup(), ganti:
Wire.begin();
Wire.setClock(100000); // 100kHz (slower, more stable)

// Default Arduino: 400kHz
```

---

## 🚨 ERROR: LED Tidak Berkedip

### Gejala
```
LED tetap off
Tidak ada indikasi perubahan status
```

### Penyebab
❌ LED rusak
❌ Kabel tidak terhubung
❌ Pin 13 bermasalah
❌ Resistor current limiting salah

### Solusi

#### Step 1: Test Blink Code
```cpp
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
}
```

Upload kode ini:
- Jika LED berkedip → OK, masalah di program utama
- Jika LED tidak berkedip → LED atau pin rusak

#### Step 2: Cek LED Polarity
```
LED anode (panjang): → 220Ω resistor → pin 13
LED cathode (pendek): → GND
```

#### Step 3: Cek Resistor
```
Equipment: Multimeter
Mode: Resistance/Ohm
Power: OFF

Measure resistor: Harus: ~220Ω ± 5%
```

#### Step 4: Ganti LED
```
- Jika semua OK tapi LED tidak nyala → LED rusak
- Ganti dengan LED baru
- Test ulang
```

---

## 📊 Common Error Codes & Meanings

| Error Code | Meaning | Solution |
|-----------|---------|----------|
| Wire error 0 | No error | - |
| Wire error 1 | Data too long | Reduce message size |
| Wire error 2 | NACK on address | Device not responding → Check I2C |
| Wire error 3 | NACK on data | Incomplete transmission → Check wiring |
| Wire error 4 | Other error | Unknown → Reset & retry |

---

## 🧪 Quick Diagnostic Flowchart

```
START
  │
  ├─→ Sensor init error?
  │    ├─ YES: Jump to "Power & Wiring Check"
  │    └─ NO: Continue
  │
  ├─→ Output stuck at one value?
  │    ├─ YES: Jump to "Calibration Reset"
  │    └─ NO: Continue
  │
  ├─→ No serial output?
  │    ├─ YES: Jump to "Serial Port Check"
  │    └─ NO: Continue
  │
  ├─→ Memory error?
  │    ├─ YES: Use FIXED version file
  │    └─ NO: Continue
  │
  └─→ All OK! ✓
  
  
Power & Wiring Check:
  ├─ Multimeter: 3.3V rail = 3.3V?
  ├─ Multimeter: GND continuity = 0Ω?
  ├─ Visual: Kabel tidak putus?
  ├─ Visual: Semua pin connected?
  └─ If all OK: Ganti sensor (mungkin rusak)

Calibration Reset:
  ├─ Input: C (clear calibration)
  ├─ Wait: 5 seconds
  ├─ Move: Gerakkan sensor
  └─ If still stuck: Check sensor connection

Serial Port Check:
  ├─ Tools → Port: Select correct COM
  ├─ Serial Monitor: Baud = 115200
  ├─ Button: Reset Arduino
  └─ If still nothing: Reupload program
```

---

## 📞 Advanced Debugging

### Enable Debug Serial Output
```cpp
#define DEBUG 1

#if DEBUG
  #define DEBUG_PRINT(x) Serial.println(x)
#else
  #define DEBUG_PRINT(x)
#endif

void setup() {
  Wire.begin();
  Serial.begin(115200);
  
  DEBUG_PRINT("Starting...");
  
  mpu1.initialize();
  if (mpu1.testConnection()) {
    DEBUG_PRINT("MPU1: OK");
  } else {
    DEBUG_PRINT("MPU1: FAILED");
  }
}
```

### Monitor Memory Usage
```cpp
// Add ini di loop (print setiap 10 detik):
static unsigned long lastMemCheck = 0;

if (millis() - lastMemCheck > 10000) {
  lastMemCheck = millis();
  
  int freeRam = freeMemory();
  Serial.print("Free RAM: ");
  Serial.print(freeRam);
  Serial.println(" bytes");
}

// Function to calculate free memory:
int freeMemory() {
  extern int __heap_start, *__brkval;
  int v;
  return (int) &v - (__brkval == 0 ? 
    (int) &__heap_start : (int) __brkval);
}
```

---

## ✅ Verification Checklist (After Fix)

Setelah fixed, verify:

- [ ] Serial Monitor menampilkan startup message
- [ ] Menampilkan: "✓ Sensor 1 OK (0x68)"
- [ ] Menampilkan: "✓ Sensor 2 OK (0x69)"
- [ ] Output terus mengalir (tidak freeze)
- [ ] Serial Plotter menunjukkan 2 line (Sensor 1 & 2)
- [ ] LED berkedip sesuai getaran
- [ ] Command R/R1/R2 berfungsi
- [ ] Command S menampilkan status
- [ ] Command C reset calibration

---

## 🆘 Masih Tidak Bisa Diperbaiki?

Jika sudah coba semua tapi masih error:

1. **Take Photos**
   - Dokumentasikan setup Anda
   - Foto wiring detail
   - Foto error message

2. **List the Problem**
   - Apa yang Anda lakukan
   - Apa error yang muncul
   - Sudah coba solusi apa saja

3. **GitHub Issues**
   - Buka issue di: https://github.com/alwinJuhendra/Alat-pendeteksi-getaran-Alwin/issues
   - Attach screenshots/photos
   - Provide detailed information

4. **Alternative: Forum Help**
   - Arduino Forum: forum.arduino.cc
   - Stack Overflow: stackoverflow.com
   - Electronics Stack Exchange: electronics.stackexchange.com

---

**Version**: 1.0 | **Last Updated**: 2026-05-30 | **Accuracy**: Verified ✓
````
