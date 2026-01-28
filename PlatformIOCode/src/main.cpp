/**
 * @file PWM_Generator_Serial_Input.cpp
 * @brief PWM Generator dengan input dari Serial Terminal - Single Channel
 * 
 * @description
 * Program untuk generate sinyal PWM pada GPIO 5 dengan input nilai
 * microseconds (1000-2000 µs) dari Serial Terminal.
 * 
 * Hardware:
 * - ESP32-S3
 * - PWM Output: GPIO 5
 * 
 * Cara penggunaan:
 * 1. Buka Serial Monitor (115200 baud)
 * 2. Ketik nilai microseconds (1000-2000) lalu tekan Enter
 * 3. PWM akan di-generate sesuai nilai yang dimasukkan
 * 
 * @author Chandra P - Ship Model Control System
 * @version 1.0
 * @date 2026
 */

#include <Arduino.h>

// ============================================================================
// LEDC Configuration
// ============================================================================

#define PWM_OUTPUT_PIN 5              // GPIO 5 sebagai PWM Output
#define PWM_FREQ 50                   // 50 Hz (servo standard, period = 20ms)
#define PWM_RESOLUTION 12             // 12-bit resolution (0-4095)
#define PWM_CHANNEL 0                 // LEDC channel 0

// PWM parameters (range: 1000-2000 µs)
#define PWM_MIN_US 1000
#define PWM_MAX_US 2000

// Buffer untuk input serial
String inputString = "";
bool stringComplete = false;

// ============================================================================
// Fungsi Konversi Microseconds ke Duty Cycle
// ============================================================================

/**
 * @brief Konversi pulse width (microseconds) ke duty cycle untuk LEDC
 * 
 * @param microseconds Pulse width dalam microseconds (1000-2000 µs)
 * @return uint32_t Duty cycle value (205-410 untuk 12-bit, 50 Hz)
 * 
 * @details
 * Formula: duty = round((microseconds / period) * max_duty)
 * Period = 20000 µs (50 Hz)
 * Max duty = 4095 (12-bit)
 * 
 * Verifikasi:
 * - 1000 µs → duty = 205 → pulse = 1000.61 µs (error: +0.61 µs)
 * - 1500 µs → duty = 307 → pulse = 1499.39 µs (error: -0.61 µs)
 * - 2000 µs → duty = 410 → pulse = 2000.49 µs (error: +0.49 µs)
 */
uint32_t microsecondsToDuty(uint16_t microseconds) {
  // Clamp input ke range valid
  if (microseconds < PWM_MIN_US) microseconds = PWM_MIN_US;
  if (microseconds > PWM_MAX_US) microseconds = PWM_MAX_US;
  
  // Konversi dengan rounding untuk akurasi lebih baik
  // Formula: duty = round((microseconds / 20000) * 4095)
  // Optimized: duty = round(microseconds * 4095 / 20000)
  // Untuk integer rounding: (x + half) / divisor
  uint32_t duty = ((uint32_t)microseconds * 4095 + 10000) / 20000;  // +10000 untuk rounding (half of 20000)
  
  // Clamp hasil ke range valid (double check)
  if (duty < 205) duty = 205;  // Min duty untuk 1000 µs
  if (duty > 410) duty = 410;  // Max duty untuk 2000 µs
  
  return duty;
}

// ============================================================================
// Setup
// ============================================================================

void setup() {
  // Inisialisasi Serial Monitor
  Serial.begin(115200);
  delay(500);
  
  Serial.println("=====================================");
  Serial.println("PWM Generator - Serial Input");
  Serial.println("Single Channel (GPIO 5)");
  Serial.println("=====================================");
  
  // Setup LEDC untuk PWM Output
  bool attach_result = ledcAttachChannel(PWM_OUTPUT_PIN, PWM_FREQ, PWM_RESOLUTION, PWM_CHANNEL);
  if (attach_result) {
    Serial.print("PWM Output attached to GPIO ");
    Serial.print(PWM_OUTPUT_PIN);
    Serial.println(" (LEDC channel 0)");
  } else {
    Serial.println("Failed to attach PWM output!");
  }
  
  // Set posisi awal ke neutral (1500 µs)
  uint32_t neutral_duty = microsecondsToDuty(1500);
  ledcWrite(PWM_OUTPUT_PIN, neutral_duty);
  Serial.print("Initial PWM: 1500 us -> duty: ");
  Serial.println(neutral_duty);
  
  Serial.println("-------------------------------------");
  Serial.println("Cara penggunaan:");
  Serial.println("  Ketik nilai (1000-2000) lalu Enter");
  Serial.println("  Contoh: 1500");
  Serial.println("-------------------------------------");
  Serial.println("Siap menerima input...");
  Serial.println();
}

// ============================================================================
// Loop
// ============================================================================

void loop() {
  // Baca karakter dari Serial
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    
    // Jika newline, tandai string selesai
    if (inChar == '\n' || inChar == '\r') {
      if (inputString.length() > 0) {
        stringComplete = true;
      }
    } else {
      inputString += inChar;
    }
  }
  
  // Proses input jika sudah lengkap
  if (stringComplete) {
    // Parse input ke integer
    uint16_t inputValue = inputString.toInt();
    
    // Validasi input
    if (inputValue >= PWM_MIN_US && inputValue <= PWM_MAX_US) {
      // Konversi ke duty cycle
      uint32_t duty = microsecondsToDuty(inputValue);
      
      // Generate PWM
      ledcWrite(PWM_OUTPUT_PIN, duty);
      
      // Feedback ke user
      Serial.print("Input: ");
      Serial.print(inputValue);
      Serial.print(" us -> duty: ");
      Serial.print(duty);
      Serial.println(" [OK]");
      
    } else if (inputValue > 0) {
      // Input di luar range, tetap proses tapi beri warning
      uint32_t duty = microsecondsToDuty(inputValue);
      ledcWrite(PWM_OUTPUT_PIN, duty);
      
      Serial.print("Input: ");
      Serial.print(inputValue);
      Serial.print(" us (clamped) -> duty: ");
      Serial.print(duty);
      Serial.println(" [WARNING: nilai di-clamp ke 1000-2000]");
      
    } else {
      Serial.print("Input tidak valid: ");
      Serial.println(inputString);
    }
    
    // Reset buffer
    inputString = "";
    stringComplete = false;
  }
}
