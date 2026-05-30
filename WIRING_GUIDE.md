````markdown
# 🔌 Panduan Wiring & Power Supply Fix

## ⚠️ CRITICAL: Voltage Level Problem

Masalah umum yang terjadi:
- I2C bus 5V terhubung ke sensor 3.3V
- Power supply 3.3V hanya dari pin Arduino 3.3V (underpowered)
- MPU6050 rusak dalam jangka panjang

---

## 📋 Solusi (Pilih Salah Satu)

### SOLUSI 1: Level Shifter (RECOMMENDED) ⭐

**Paling aman & reliable**

```
┌──────────────────┐
│   Arduino Uno    │
│  5V Logic Level  │
│  SDA (A4) ──┐    │
│  SCL (A5) ──┤    │
│  5V ────────┤    │
│  GND ────────┤    │
└──────────────┼────┘
               │
        ┌──────▼──────┐
        │ LEVEL SHIFTER │
        │ (IIC-LSM)    │
        │  +5V  +3.3V  │
        │  GND1 GND2   │
        │  HV1↔LV1     │
        │  HV2↔LV2     │
        └──────┬─┬──────┘
               │ │
          ┌────┴─┴──────┐
          │  MPU6050 ×2 │
          │ VCC: 3.3V ✓ │
          │ SDA, SCL    │
          └─────────────┘
```

**Level Shifter yang cocok:**
- IIC-LSM (Recommended, ~Rp 30K)
- TXS0102 (IC alternative, ~Rp 15K)
- TXB0104 (IC alternative, ~Rp 15K)

**Keuntungan:**
✓ Proper voltage translation
✓ Aman untuk sensor
✓ Industrial standard
✓ Reliable connection

---

### SOLUSI 2: Pull-Up Resistors + Power Fix (Budget)

**Murah, cukup praktis untuk hobby project**

```
Arduino 5V
    │
    └─┬─────────────────┐
      │ 4.7K resistor   │ 4.7K resistor
      │                 │
    SDA ──────────────────── (ke Sensor SDA)
    SCL ──────────────────── (ke Sensor SCL)

┌─────────────────────────────┐
│   MPU6050 × 2               │
│ VCC: 3.3V (dari PSU)       │
│ GND: Common with Arduino   │
│ SDA: Pulled to Arduino     │
│ SCL: Pulled to Arduino     │
└─────────────────────────────┘
```

**Komponen:**
- 2× Resistor 4.7K ohm (atau 2.2K)
- External 3.3V Power Supply (500mA min)

**Keuntungan:**
✓ Murah (~Rp 1K)
✓ Minimal komponen
✓ Masih acceptable untuk hobby

**Risiko:**
⚠️ Sensor mungkin overstress jangka panjang
⚠️ Koneksi kurang reliable

---

## 🔋 Power Supply 3.3V yang Tepat

### Option A: USB-to-3.3V Module (SIMPLEST) ✓

```
┌──────────────────┐
│   USB Power      │
│   5V Input       │
│                  │
│   AMS1117 IC     │
│   Regulator      │
│                  │
│   3.3V Output    │
└──────────────────┘
         │
    ┌────▼─────┐
    │ Capacitor │ 10µF
    │ + GND     │
    └────┬─────┘
         │
    ┌────▼──────────┐
    │ MPU6050 ×2    │
    │ VCC: 3.3V ✓   │
    └───────────────┘
```

**Harga:** ~Rp 30K-50K
**Kapasitas:** 500mA - 1A (cukup untuk 2 sensor)
**Tersedia di:** Tokopedia, Lazada, Shopee

---

### Option B: AMS1117-3.3 Regulator (RELIABLE) ⭐

```
Arduino 5V Supply
      │
      ├─┐
      │ │ 100µF Capacitor
      │ ├────┐
      │ │    │
      ├─┼─┬──▼──┬─────────────┐
      │ │ │     │  AMS1117    │
      │ │ │  IN │    3.3V REG │
     GND│ │     │          OUT├─┬─────┐
      │ │ └─────┤             │ │ 10µF│
      │ └──────GND        Capa │GND  │
      │                    │    │    │
      │                    └────┼────┘
      │                         │
      └──────────────────────┬──┴──┐
                             │VCC  │
                        ┌────┴─────┴──┐
                        │  MPU6050 ×2  │
                        │ 3.3V Power ✓ │
                        └──────────────┘
```

**Komponen:**
- 1× AMS1117-3.3 IC (~Rp 5K)
- 2× Capacitor 100µF & 10µF (~Rp 3K)
- Heat sink (recommended for continuous use)

**Harga Total:** ~Rp 20-30K
**Kapasitas:** 1A (excellent untuk 2 sensor)
**Keandalan:** Very High ⭐⭐⭐⭐⭐

**Cara pasang:**
1. Pin IN → Arduino 5V (via 100µF cap)
2. Pin GND → Arduino GND
3. Pin OUT → MPU6050 VCC (via 10µF cap)

---

### Option C: Dedicated 3.3V Lab PSU (PROFESSIONAL)

Untuk requirement yang sangat ketat:
- Regulated 3.3V output
- Min 500mA capacity
- Current limiting feature
- Voltage monitoring

**Harga:** ~Rp 200K+

---

## ✅ Complete Wiring Checklist

Sebelum power on, verifikasi:

- [ ] **Power Supply**
  - [ ] 3.3V output stable (cek multimeter)
  - [ ] Kapasitas min 500mA
  - [ ] Grounded dengan Arduino GND

- [ ] **I2C Connections**
  - [ ] SDA (A4) terhubung ke Sensor1 & Sensor2 (shared)
  - [ ] SCL (A5) terhubung ke Sensor1 & Sensor2 (shared)
  - [ ] Pull-up resistor 4.7K pada SDA dan SCL
  - [ ] Koneksi rapi (< 30cm recommended)

- [ ] **Ground**
  - [ ] Arduino GND = Sensor1 GND = Sensor2 GND (common)
  - [ ] PSU GND = Arduino GND (common)

- [ ] **Address Selection**
  - [ ] Sensor 1: AD0 pin → GND (Address 0x68)
  - [ ] Sensor 2: AD0 pin → 3.3V (Address 0x69)

- [ ] **Level Shifter (jika pakai)**
  - [ ] Arduino side (5V) powered
  - [ ] Sensor side (3.3V) powered
  - [ ] Terhubung dengan benar ke SDA/SCL

- [ ] **LED Indicator**
  - [ ] LED anode → 220Ω resistor → Arduino pin 13
  - [ ] LED cathode → Arduino GND

---

## 🧪 Testing Checklist

Setelah wiring selesai:

```
1. POWER OFF
   - Disconnect power dari Arduino
   - Cek kabel tidak ada yang short

2. MULTIMETER CHECK
   - Measure 3.3V supply
   - Harus: 3.3V ± 0.2V
   - Measure GND continuity
   - Harus: 0Ω resistance

3. VISUAL INSPECTION
   - Cek solder joints rapi
   - Cek polaritas power (red=+, black=-)
   - Cek resistor nilai tepat (4.7K, bukan 47K!)

4. POWER ON
   - Hubung USB Arduino
   - Monitor 3.3V supply (harus tetap 3.3V)
   - Monitor current (< 100mA idle, acceptable)

5. I2C SCAN
   - Upload I2C Scanner code
   - Buka Serial Monitor @ 115200
   - Cek output:
     Found device at 0x68 ✓
     Found device at 0x69 ✓

6. MAIN PROGRAM
   - Upload MPU6050_Optimized_UnoNano_FIXED.ino
   - Cek output di Serial Monitor
   - Cek LED blink sesuai getaran
```

---

## 🚨 Troubleshooting Wiring

### Sensor tidak terdeteksi (0x68 atau 0x69 tidak ketemu)

**Cek urut:**

1. **Voltage Check**
   ```
   Multimeter Mode: DC Voltage
   - Measure VCC pin sensor vs GND
   - Harus: 3.3V ± 0.2V
   - Jika < 3.1V atau > 3.5V → Power supply problem
   ```

2. **Ground Continuity Check**
   ```
   Multimeter Mode: Ohm / Resistance
   - Measure Arduino GND vs Sensor GND
   - Harus: 0Ω (or very close 0.1Ω)
   - Jika > 1Ω → Kabel putus/loose
   ```

3. **Pull-Up Resistor Check**
   ```
   Multimeter Mode: Ohm
   - Remove board from power
   - Measure A4 pin vs 5V rail
   - Harus: 4.7K ohm (± 5%)
   - Jika open → Resistor tidak terpasang
   ```

4. **I2C Bus Voltage Check**
   ```
   (Power ON)
   Multimeter Mode: DC Voltage
   - Measure SDA vs GND
   - Measure SCL vs GND
   - Harus: ~3.3V saat idle, pulses lower
   - Jika 0V → Stuck low (short circuit)
   - Jika 5V → Level shifter not working
   ```

5. **Ad0 Pin Check**
   ```
   Multimeter Mode: DC Voltage
   - Sensor 1 AD0 pin vs GND → Harus 0V (GND)
   - Sensor 2 AD0 pin vs GND → Harus 3.3V
   - Jika salah → Address conflict
   ```

---

## 📊 Reference Voltage Values

| Measurement | Should Be | Note |
|-------------|-----------|------|
| 3.3V Rail | 3.3V ± 0.2V | ✓ Acceptable: 3.1V - 3.5V |
| SDA Idle | ~3.3V | Can drop to 0V during comm |
| SCL Idle | ~3.3V | Can drop to 0V during comm |
| GND Continuity | 0Ω | Absolute requirement |
| Pull-Up Resistor | 4.7K ± 5% | 4460Ω - 4940Ω acceptable |
| Sensor Current | < 50mA | 2 sensors combined |
| Arduino GND to PSU GND | 0Ω | MUST be common |

---

## 🎯 Quick Fix Checklist (Jika masih error)

Jika sudah cek semuanya tapi masih error:

1. **Ganti kabel I2C**
   - Gunakan kabel baru (< 30cm)
   - Jangan gunakan kabel terlalu panjang

2. **Lepas semua komponen lain**
   - Upload ke Arduino yang bersih (hanya I2C)
   - Exclude sensor lain yang mungkin conflict

3. **Reduce I2C Speed**
   - Edit di code: `Wire.setClock(100000);` (dari 400kHz ke 100kHz)
   - More stable tapi lebih lambat

4. **Ganti Sensor**
   - Mungkin sensor rusak
   - Test dengan sensor yang berbeda

5. **Ganti Arduino**
   - Mungkin port A4/A5 Arduino rusak
   - Test dengan Arduino yang berbeda

---

## 📝 Wiring Diagram Lengkap (High Resolution)

```
┌─────────────────────────────────────────────────────────────┐
│                      Arduino Uno                            │
│  ┌──────────────────────────────────────────────────────┐   │
│  │ 5V                                                   │   │
│  │ │                    ┌─────────────────────────────┐ │   │
│  │ │                    │        100µF Cap          │ │   │
│  │ │                    └──┬────────────────────┬────┘ │   │
│  │ │  ┌──────────────────┐ │                    │      │   │
│  │ ├──┤ 4.7K Pull-Up ────┼─┼────────┐     ┌─────┴─┐   │   │
│  │ │  └──────────────────┘ │        │     │       │   │   │
│  │ │                       │    [AMS1117-3.3]    │   │   │
│  │ │  ┌──────────────────┐ │     │       │   │   │   │   │
│  │ ├──┤ 4.7K Pull-Up ────┼─┼────────┐    │   │   │   │   │
│  │ │  └──────────────────┘ │        │    └─┬─┴─┐ │   │   │
│  │ │                       │     ┌──┘   10µF │ │ │   │   │
│  │ └───────────────────────┘     └───────┴───┘ │   │   │
│  │  A4(SDA)         ─────────────────────────┐  │   │   │
│  │  A5(SCL)         ─────────────────────────┤──┐  │   │
│  │  GND ─────────────────────────────────────┼──┼──┘   │   │
│  │                                           │  │  │   │
│  └───────────────────────────────────────────┼──┼──┘   │   │
│                                              │  │      │   │
│  LED Indicator ─→ Pin 13 ──────┐            │  │      │   │
│                                 │            │  │      │   │
└─────────────────────────────────┼────────────┼──┼──────┘   │
                                  │            │  │           │
                            220Ω  │      I2C Bus  │           │
                            ├─────┘            │  │           │
                            │                  │  │           │
                          ┌─┴──────────────────┴──┴────┐      │
                          │  MPU6050 #1 (0x68)         │      │
                          │  VCC ───────────────→ 3.3V ✓      │
                          │  GND ───────────────→ GND         │
                          │  SDA ───────────────→ A4          │
                          │  SCL ───────────────→ A5          │
                          │  AD0 ───────────────→ GND         │
                          └────────────────────────────┘      │
                                                                │
                          ┌────────────────────────────┐      │
                          │  MPU6050 #2 (0x69)        │      │
                          │  VCC ───────────────→ 3.3V ✓     │
                          │  GND ───────────────→ GND        │
                          │  SDA ───────────────→ A4         │
                          │  SCL ───────────────→ A5         │
                          │  AD0 ───────────────→ 3.3V      │
                          └────────────────────────────┘     │
```

---

## ✨ Pro Tips

1. **Use Breadboard for Testing**
   - Easier to debug & modify
   - Not permanent until working
   - Easier to troubleshoot

2. **Label Your Wires**
   - Use tape labels
   - Color coding: Red=5V, Black=GND, Yellow=SDA, Green=SCL
   - Prevent confusion

3. **Take Photos**
   - Document working setup
   - Easier to recreate if something breaks
   - Reference for future projects

4. **Keep Spare Components**
   - Extra resistors, capacitors
   - Extra MPU6050 modules
   - Quick replacement jika ada yang error

---

**Version**: 1.0 | **Last Updated**: 2026-05-30
````
