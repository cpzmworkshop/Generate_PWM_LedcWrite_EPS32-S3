# PWM Generator - Serial Input

Program untuk generate sinyal PWM pada ESP32-S3 (ledcWrite method) dengan input nilai microseconds dari Serial Terminal.

## Deskripsi

Program ini memungkinkan user untuk mengontrol sinyal PWM secara manual melalui Serial Monitor. Nilai pulse width dalam microseconds (1000-2000 µs) dimasukkan melalui terminal, kemudian dikonversi ke duty cycle dan di-output ke GPIO 5.

## Hardware

| Komponen | Keterangan |
|----------|------------|
| Microcontroller | ESP32-S3 |
| PWM Output Pin | GPIO 5 |
| Baud Rate | 115200 |

## Konfigurasi PWM

| Parameter | Nilai | Keterangan |
|-----------|-------|------------|
| Frekuensi | 50 Hz | Standard servo frequency |
| Period | 20 ms | 1/50 Hz = 20000 µs |
| Resolusi | 12-bit | Range duty: 0-4095 |
| LEDC Channel | 0 | ESP32 LEDC channel |

## Range Input dan Output

| Input (µs) | Duty Cycle | Pulse Width Actual | Error |
|------------|------------|-------------------|-------|
| 1000 | 205 | 1000.61 µs | +0.61 µs |
| 1500 | 307 | 1499.39 µs | -0.61 µs |
| 2000 | 410 | 2000.49 µs | +0.49 µs |

> Error maksimal: ±0.61 µs (sangat kecil, acceptable untuk servo/ESC)

## Cara Penggunaan

1. **Upload program** ke ESP32-S3
2. **Buka Serial Monitor** dengan baud rate 115200
3. **Ketik nilai** microseconds (1000-2000) lalu tekan **Enter**
4. **PWM akan di-generate** sesuai nilai yang dimasukkan

### Contoh Input

```
1500      → PWM 1500 µs (posisi tengah/neutral)
1000      → PWM 1000 µs (posisi minimum)
2000      → PWM 2000 µs (posisi maksimum)
1200      → PWM 1200 µs
1800      → PWM 1800 µs
```

## Contoh Output Serial Monitor

```
=====================================
PWM Generator - Serial Input
Single Channel (GPIO 5)
=====================================
PWM Output attached to GPIO 5 (LEDC channel 0)
Initial PWM: 1500 us -> duty: 307
-------------------------------------
Cara penggunaan:
  Ketik nilai (1000-2000) lalu Enter
  Contoh: 1500
-------------------------------------
Siap menerima input...

Input: 1200 us -> duty: 246 [OK]
Input: 1800 us -> duty: 369 [OK]
Input: 2500 us (clamped) -> duty: 410 [WARNING: nilai di-clamp ke 1000-2000]
```

## Fungsi Utama

### `microsecondsToDuty(uint16_t microseconds)`

Konversi pulse width (microseconds) ke duty cycle untuk LEDC.

**Parameter:**
- `microseconds`: Pulse width dalam microseconds (1000-2000 µs)

**Return:**
- `uint32_t`: Duty cycle value (205-410 untuk 12-bit, 50 Hz)

**Formula:**
```cpp
duty = round((microseconds / 20000) * 4095)
// Optimized dengan integer rounding:
duty = ((uint32_t)microseconds * 4095 + 10000) / 20000;
```

## Diagram Alur

```
┌─────────────────┐
│  Serial Input   │
│  (1000-2000 µs) │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ microsecondsToDuty() │
│  - Clamp input  │
│  - Konversi     │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   ledcWrite()   │
│   GPIO 5        │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   PWM Output    │
│   50 Hz Signal  │
└─────────────────┘
```

## Wiring Diagram

```
ESP32-S3
┌──────────────┐
│              │
│    GPIO 5 ───┼──────► PWM Output (ke Servo/ESC)
│              │
│        GND ──┼──────► GND
│              │
└──────────────┘
```

## Catatan

1. **Nilai di luar range** (< 1000 atau > 2000) akan di-clamp secara otomatis ke batas terdekat
2. **Posisi awal** PWM adalah 1500 µs (neutral/tengah)
3. Program menggunakan **LEDC** (LED Controller) ESP32 untuk generate PWM dengan akurasi tinggi
4. **Frekuensi 50 Hz** kompatibel dengan sebagian besar servo motor dan ESC

## Referensi

- [ESP32 LEDC Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/ledc.html)
- [Arduino ESP32 ledcWrite](https://github.com/espressif/arduino-esp32)

## Author

Chandra P 
Version: 1.0  
Date: 2026

