````markdown
# 🔊 Alat Pendeteksi Getaran Dual Sensor MPU6050

Sistem deteksi getaran real-time menggunakan dua sensor MPU6050 (6-DOF IMU) yang terhubung ke Arduino Uno/Nano dengan fitur kalibrasi presisi tinggi dan monitoring LED.

## 📋 Daftar Isi

- [Deskripsi Project](#deskripsi-project)
- [Fitur Utama](#fitur-utama)
- [Komponen Hardware](#komponen-hardware)
- [Pinout & Wiring](#pinout--wiring)
- [Spesifikasi Sensor](#spesifikasi-sensor)
- [Instalasi Software](#instalasi-software)
- [Command Reference](#command-reference)
- [Cara Penggunaan](#cara-penggunaan)
- [Troubleshooting](#troubleshooting)

---

## 📖 Deskripsi Project

Proyek ini adalah sistem deteksi getaran dual-sensor yang mengukur akselerasi pada tiga sumbu (X, Y, Z) dari dua lokasi berbeda secara simultan. Output ditampilkan via Serial Plotter Arduino IDE dan indikator LED pada Arduino yang berkedip sesuai intensitas getaran.

**Aplikasi:**
- Monitoring getaran mesin industri
- Deteksi kerusakan/anomali pada peralatan
- Sistem early warning untuk maintenance
- Research & development sistem vibration sensing

---

## ⚡ Fitur Utama

### 1. **Dual Sensor Independent**
- Sensor 1 (Address: 0x68) - AD0 = LOW
- Sensor 2 (Address: 0x69) - AD0 = HIGH
- Baca data simultaneously via I2C bus

### 2. **Custom Precision Calibration**
```
R   - Reset Integer (xx.00)     → Kasar, tahan noise
R1  - Reset 1 Decimal (xx.x0)   → Rekomendasi (balance)
R2  - Reset 2 Decimals (xx.xx)  → Presisi tinggi
```

### 3. **Real-time Monitoring**
- Sampling rate: 20ms per data point
- Buffer 50 sampel → ~1 detik data
- Output ke Serial Plotter untuk visualisasi live
- LED indikator dengan blink rate dinamis

### 4. **Memory Optimized**
- Optimized untuk Arduino Uno/Nano (2KB SRAM)
- PROGMEM strings (save Flash)
- Quantized data storage (uint8 bukan float)
- Total SRAM usage: ~1.2KB (59% of available)

### 5. **Status Code & Vibration Level**
- 9 status level (0-8) berdasarkan amplitude
- Automatic mapping ke range 0-100
- Linear interpolation untuk smooth transition

---

## 🛠️ Komponen Hardware

### Komponen Utama
| Komponen | Jumlah | Spesifikasi | Harga |
|----------|--------|-------------|-------|
| Arduino Uno/Nano | 1 | ATmega328P, 5V | ~Rp 50K-100K |
| MPU6050 Module | 2 | 3-axis Gyro + 3-axis Accel | ~Rp 50K-80K/pc |
| Level Shifter IIC | 1 | 5V ↔ 3.3V converter | ~Rp 30K |
| Resistor 4.7K | 2 | Pull-up resistors | ~Rp 1K |
| Power Supply 3.3V | 1 | Min 500mA capacity | ~Rp 50K |
| Kabel Jumper | 10+ | Male-Male & Female | ~Rp 10K |
| USB Cable | 1 | Type-B (untuk Arduino) | ~Rp 20K |

### Opsi Power Supply 3.3V
- **USB-to-3.3V Module** (Murah, simple)
- **AMS1117-3.3 Regulator** (Stabil, rekomendasi)
- **Dedicated 3.3V Power Supply**

**❌ JANGAN gunakan pin 3.3V Arduino** (hanya max 50mA, tidak cukup untuk 2 sensor)

---

## 📍 Pinout & Wiring

### Arduino Uno/Nano Pinout
```
┌─────────────────────────────────┐
│    Arduino Uno / Nano           │
│  TX(0) ┌──────────────┐ VIN     │
│  RX(1) │              │ GND     │
│   .... │              │ RESET   │
│  SDA(A4)────────────┐ │ 3.3V    │
│  SCL(A5)────────────┤ │ 5V      │
│   GND ──────────────┤ │ GND     │
│   .... │            │ │ AREF    │
│  13   │            │ │ 0       │
└──────────────────────────���─────┘
         ↓
    I2C Bus Line
```

### Wiring Diagram Lengkap (RECOMMENDED)

```
┌────────────────────────────────────────────────────────┐
│                  Arduino Uno                           │
│  +5V ─────┐                                            │
│  GND ─────┼────────────────┐                           │
│  A4 (SDA) │ 4.7K ──────┐   │                           │
│  A5 (SCL) │ 4.7K ──────┤   │                           │
└───────────┼─────┬──────┼───┼────────────────────────┘
            │     │      │   │
     ┌──────┴─────┴──────┴───┴────┐
     │   I2C Bus (5V Level)       │
     └──────┬─────┬───────────────┘
            │     │
     ┌──────┴─────┴──────┐
     │   LEVEL SHIFTER   │
     │   (IIC-SHT30)     │
     │  +5V  +3.3V       │
     │  GND1  GND2       │
     │  HV1↔LV1 (SDA)    │
     │  HV2↔LV2 (SCL)    │
     └──────┬─────┬──────┘
            │     │
            │     └─────┐
            └───────────┼───┐
                        │   │
        ┌───────────────┴───┴────────┐
        │     Sensor 1 (0x68)        │
        │  VCC: 3.3V                 │
        │  GND: GND                  │
        │  SDA: ──┬──────────────     │
        │  SCL: ──┴──────────────     │
        │  AD0: GND (low)             │
        │  INT: (optional)            │
        └────────────────────────────┘

        ┌───────────────┬───────────┐
        │   Sensor 2 (0x69)        │
        │  VCC: 3.3V               │
        │  GND: GND                │
        │  SDA: ──┬─────────────    │
        │  SCL: ──┴─────────────    │
        │  AD0: 3.3V (high)         │
        │  INT: (optional)          │
        └──────────────────────────┘
```

### Pin Connections Detail

| Arduino Pin | Sensor Pin | Sensor 1 | Sensor 2 | Notes |
|-------------|-----------|----------|----------|-------|
| A4 (SDA) | SDA | ✓ | ✓ | I2C Data Line (shared) |
| A5 (SCL) | SCL | ✓ | ✓ | I2C Clock Line (shared) |
| GND | GND | ✓ | ✓ | Common Ground |
| 3.3V Supply | VCC | ✓ | ✓ | **500mA capacity min** |
| GND | AD0 | ✓ | ✗ | Low = Address 0x68 |
| 3.3V | AD0 | ✗ | ✓ | High = Address 0x69 |
| INT | INT | Optional | Optional | Interrupt pin (not used) |

---

## 📊 Spesifikasi Sensor MPU6050

### Accelerometer Specifications
```
Measurement Range:     ±2g, ±4g, ±8g, ±16g
Resolution:            14-bit
Sensitivity:           16,384 LSB/g (at ±2g range)
Accuracy:              ±3% typical
Output Rate:           Up to 1 kHz
```

### Gyroscope Specifications
```
Measurement Range:     ±250°/s, ±500°/s, ±1000°/s, ±2000°/s
Resolution:            16-bit
Sensitivity:           131 LSB/(°/s) (at ±250°/s range)
Accuracy:              ±2% typical
Output Rate:           Up to 1 kHz
```

### Communication
```
Protocol:              I2C (SMBus compatible)
Address:               0x68 or 0x69 (selectable via AD0 pin)
Bus Speed:             100 kHz - 400 kHz (400 kHz recommended)
```

### Power
```
Operating Voltage:     3.0V - 3.5V (3.3V typical)
Current (Operating):   3.5 mA typical
Current (Standby):     5 µA typical
```

---

## 💾 Instalasi Software

### 1. Arduino IDE Setup
```
1. Download Arduino IDE dari: https://www.arduino.cc/en/software
2. Install IDE sesuai OS Anda (Windows/Mac/Linux)
3. Launch Arduino IDE
```

### 2. Install Required Libraries
```
Sketch → Include Library → Manage Libraries
```

Cari dan install:
- **I2Cdev** by Jeff Rowberg
  - GitHub: https://github.com/jrowberg/i2cdevlib
  - Versi: latest

- **MPU6050** by Jeff Rowberg
  - Part dari I2Cdev library
  - Lokasi: `Arduino/libraries/I2Cdevlib/Arduino/MPU6050`

### 3. Upload Program
```
1. Pilih Board: Tools → Board → Arduino Uno (atau Nano)
2. Pilih Port: Tools → Port → COMX (sesuaikan)
3. Copy-paste code dari: MPU6050_Optimized_UnoNano_FIXED.ino
4. Klik Upload (Ctrl+U)
5. Tunggu hingga selesai
```

### 4. Test Setup
```
1. Buka Serial Monitor: Tools → Serial Monitor
2. Set Baud Rate: 115200
3. Seharusnya tampil:
   ✓ Sensor 1 OK (0x68)
   ✓ Sensor 2 OK (0x69)
   Available Commands:
   - R, R1, R2, S, C
```

---

## 🎮 Command Reference

### Calibration Commands

#### **R - Reset Integer Only**
```
Ekstraksi: xx.00 (integer only)
Presisi: Rendah (Kasar)
Penggunaan: Untuk noise reduction yang agresif

Contoh:
Raw Level: 50.75
├─ Extract: 50.00
├─ Hitung: 50.75 - 50.00 = 0.75
└─ Display (×10): 7.5

Input: R
Output: ✓ Reset mode R applied
```

#### **R1 - Reset 1 Decimal Place** ⭐ **RECOMMENDED**
```
Ekstraksi: xx.x0 (1 decimal)
Presisi: Medium (Balanced)
Penggunaan: Kalibrasi normal (rekomendasi)

Contoh:
Raw Level: 50.75
├─ Extract: 50.7
├─ Hitung: 50.75 - 50.7 = 0.05
└─ Display (×10): 0.5

Input: R1
Output: ✓ Reset mode R1 applied
        Sensor 1 Offset: 50.7
        Sensor 2 Offset: 45.3
```

#### **R2 - Reset 2 Decimal Places**
```
Ekstraksi: xx.xx (2 decimals)
Presisi: Tinggi (Akurat)
Penggunaan: Untuk aplikasi presisi tinggi

Contoh:
Raw Level: 50.75
├─ Extract: 50.75
├─ Hitung: 50.75 - 50.75 = 0.00
└─ Display (×10): 0.0

Input: R2
Output: ✓ Reset mode R2 applied
        Sensor 1 Offset: 50.75
        Sensor 2 Offset: 45.32
```

### Monitoring Commands

#### **S - Show Calibration Status**
```
Input: S
Output:
╔════════════════════════════════════════╗
║     CALIBRATION STATUS                ║
╠════════════════════════════════════════╣
║ Mode: R1 ACTIVE                        ║
║ Sensor 1: 50.7                        ║
║ Sensor 2: 45.3                        ║
╚════════════════════════════════════════╝
```

#### **C - Clear Calibration**
```
Input: C
Output: Calibration cleared!
        (Kembali ke nilai raw tanpa offset)
```

---

## 🎯 Cara Penggunaan

### Step-by-Step Penggunaan Normal

```
1. SETUP HARDWARE
   ├─ Pasang 2 MPU6050 di lokasi berbeda
   ├─ Hubung via I2C bus (shared SDA/SCL)
   ├─ Berikan power 3.3V (min 500mA)
   └─ Upload code ke Arduino

2. STARTUP
   └─ Buka Serial Monitor @ 115200 baud
   └─ Tunggu data mulai mengalir

3. INITIAL OBSERVATION
   ├─ Amati output di Serial Plotter
   ├─ Lihat nilai vibration level berubah
   ├─ Cek LED berkedip sesuai getaran
   └─ Tunggu 5-10 detik

4. CALIBRATION (Optional)
   ├─ Jika ingin baseline = current reading
   ├─ Ketik: R1 (recommended)
   ├─ Offset akan tersimpan
   └─ Display sekarang = perbedaan dari offset

5. MONITORING
   ├─ Lihat Serial Plotter untuk visualisasi
   ├─ Intensitas LED menunjukkan severity
   ├─ Command S untuk lihat status kalibrasi
   └─ Command C untuk reset ke kondisi awal
```

### Interpretasi Output

#### Status Code Levels
```
0 = Stationary    (< 0.05g)       → LED off/slow blink (3s)
1 = Very Low      (0.05-0.10g)    → Blink 2s
2 = Low           (0.10-0.20g)    → Blink 1.5s
3 = Low-Medium    (0.20-0.40g)    → Blink 1s
4 = Medium        (0.40-1.00g)    → Blink 750ms
5 = Medium-High   (1.00-2.00g)    → Blink 500ms
6 = High          (2.00-5.00g)    → Blink 250ms
7 = Very High     (5.00-10.00g)   → Blink 150ms
8 = Critical      (> 10.00g)      → Blink 50ms (ON)
```

#### Serial Plotter Interpretation
```
Output Range: 0.0 - 100.0

Display Value = (Vibration Level - Calibration Offset) × 10

Contoh:
- Ketika display = 50.0 → Vibration level di tengah range
- Ketika display = 0.0 → Sesuai dengan offset (baselined)
- Ketika display = 100.0 → Critical vibration level
```

---

## 🔧 Troubleshooting

### Error: "Sensor 1 FAILED!"
**Penyebab:** Sensor tidak terdeteksi I2C

**Solusi:**
1. Cek power supply 3.3V (harus stabil 3.3V ± 0.1V)
2. Cek kabel SDA/SCL tidak putus
3. Cek AD0 pin pada Sensor 1 terhubung ke GND
4. Cek pull-up resistor 4.7K di SDA dan SCL
5. Jalankan I2C Scanner (lihat bagian Testing)

### Error: "Not enough memory"
**Penyebab:** RAM Arduino overload

**Status Program:**
- Program sudah dioptimasi untuk Uno/Nano
- Jika masih error, gunakan Arduino Mega

**Solusi:**
1. Pastikan menggunakan file: `MPU6050_Optimized_UnoNano_FIXED.ino`
2. Jangan tambah buffer size di atas 50
3. Jangan tambah variabel global baru

### Output Stuck di Satu Nilai
**Penyebab:** Sensor tidak membaca data atau kalibrasi salah

**Solusi:**
1. Command C untuk clear calibration
2. Tunggu 10 detik untuk data terisi buffer
3. Cek koneksi sensor (gerakkan untuk trigger output)
4. Cek power supply (multimeter di VCC = 3.3V)

### I2C Communication Error
**Penyebab:** Voltage mismatch atau pull-up issue

**Solusi:**
1. Gunakan level shifter (IIC-LSM module)
2. Pastikan pull-up resistors 4.7K terpasang
3. Cek GND umum Arduino dan sensor
4. Kurangi kabel I2C (< 30cm recommended)

### Serial Monitor Tidak Menampilkan Apa-apa
**Penyebab:** Port salah atau baud rate salah

**Solusi:**
1. Cek Tools → Port (pilih COM port yang benar)
2. Cek Tools → Board (Arduino Uno/Nano sesuaikan)
3. Set Serial Monitor baud rate: 115200
4. Tekan reset button di Arduino

### LED Tidak Berkedip
**Penyebab:** LED rusak atau pin output bermasalah

**Solusi:**
1. Cek LED terpasang dengan benar di pin 13
2. Test dengan blink example
3. Ganti LED yang baru
4. Cek resistor current limiting (jika diperlukan)

---

## 📈 Testing I2C Connection

### I2C Scanner Code
```cpp
#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200);
}

void loop() {
  Serial.println("Scanning I2C...");
  int count = 0;
  
  for (byte i = 1; i < 120; i++) {
    Wire.beginTransmission(i);
    if (Wire.endTransmission() == 0) {
      count++;
      Serial.print("Found device at 0x");
      Serial.println(i, HEX);
    }
  }
  
  if (count == 0) Serial.println("No devices found!");
  delay(5000);
}
```

**Expected Output:**
```
Scanning I2C...
Found device at 0x68
Found device at 0x69

(atau jika ada level shifter)
Found device at 0x68
Found device at 0x69
```

---

## 📝 Catatan Teknis

### Memory Optimization Details
```
Original Version:
- Buffer: float[200] × 2 = 1600 bytes
- Strings: UART = ~300 bytes
- Total: ~2000 bytes RAM (too much!)

Optimized Version:
- Buffer: uint8[50] × 2 = 100 bytes
- Strings: PROGMEM = 20 bytes RAM used
- Total: ~1200 bytes RAM (59% safe!)
```

### Sampling & Buffer Strategy
```
Sample Rate: 20ms per sample
Buffer Size: 50 samples
Total Time: 50 × 20ms = 1000ms (1 detik)

RMS Calculation: sqrt(Σ(accel²) / N)
Output: (RMS - Offset) × Display Multiplier
```

### Linear Mapping Thresholds
```
0.05g - 0.10g  → 0-5 level
0.10g - 0.20g  → 5-15 level
0.20g - 0.40g  → 15-40 level
0.40g - 1.00g  → 40-50 level
1.00g - 2.00g  → 50-70 level
2.00g - 5.00g  → 70-90 level
5.00g - 10.00g → 90-100 level
> 10.00g       → 100 level (critical)
```

---

## 📚 Referensi & Resources

- **MPU6050 Datasheet**: https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/
- **I2Cdevlib GitHub**: https://github.com/jrowberg/i2cdevlib
- **Arduino I2C Guide**: https://www.arduino.cc/en/Reference/Wire
- **Level Shifting Guide**: https://learn.sparkfun.com/tutorials/logic-levels

---

## 📄 Lisensi

Open source project untuk keperluan educational dan research.

---

## 👨‍💻 Author & Support

Project by: **@alwinJuhendra**

Untuk issues atau pertanyaan:
- GitHub Issues: https://github.com/alwinJuhendra/Alat-pendeteksi-getaran-Alwin/issues
- Cek Troubleshooting section di atas

---

**Last Updated**: 2026-05-30 | **Version**: 4.2 (Optimized for Uno/Nano)
````
