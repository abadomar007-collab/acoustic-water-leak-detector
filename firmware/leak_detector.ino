/*
 * Acoustic Water Leak Detector - Starter Firmware (v0.1-alpha)
 * Target: ESP32
 * License: MIT
 *
 * Description:
 * Samples pipe-borne acoustic signals via ADC, computes signal RMS energy,
 * and triggers an automatic valve shutoff after sustained anomaly detection.
 * Future iterations will integrate FFT spectral bands and TinyML inference.
 */

#include <Arduino.h>

// --- Pin Definitions ---
constexpr int ACOUSTIC_PIN   = 34;  // ADC1 channel (input only)
constexpr int RELAY_PIN      = 26;  // Controls solenoid valve relay
constexpr int STATUS_LED_PIN = 2;   // Built-in LED for local alert

// --- Sampling & Detection Parameters ---
constexpr int   SAMPLE_WINDOW_MS   = 100;   // Sampling window in milliseconds
constexpr float LEAK_RMS_THRESHOLD = 450.0; // Baseline threshold (requires calibration)
constexpr int   CONFIRM_CYCLES     = 10;    // Consecutive windows before triggering shutoff

int anomalyCounter = 0;
bool valveShutoff  = false;

float computeSignalRMS(int windowMs) {
    unsigned long startTime = millis();
    double sumSquares = 0.0;
    unsigned long sampleCount = 0;

    // Approximate DC midpoint for 12-bit ESP32 ADC (0 - 4095)
    constexpr float dcOffset = 2048.0;

    while (millis() - startTime < (unsigned long)windowMs) {
        int raw = analogRead(ACOUSTIC_PIN);
        float centered = (float)raw - dcOffset;
        sumSquares += (double)(centered * centered);
        sampleCount++;
    }

    if (sampleCount == 0) return 0.0f;
    return sqrt(sumSquares / (double)sampleCount);
}

void triggerShutoff() {
    valveShutoff = true;
    digitalWrite(RELAY_PIN, HIGH);      // Adjust HIGH/LOW based on relay trigger type
    digitalWrite(STATUS_LED_PIN, HIGH);
    Serial.println("[ALERT] Sustained acoustic anomaly detected. Valve shutoff engaged.");
}

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);

    pinMode(RELAY_PIN, OUTPUT);
    pinMode(STATUS_LED_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(STATUS_LED_PIN, LOW);

    Serial.println("Acoustic Water Leak Detector (v0.1-alpha) initialized.");
}

void loop() {
    if (valveShutoff) {
        // Hold shutoff state until manual reset
        delay(1000);
        return;
    }

    float rms = computeSignalRMS(SAMPLE_WINDOW_MS);
    Serial.print("Acoustic RMS: ");
    Serial.println(rms, 2);

    // TODO: Replace RMS threshold with FFT spectral features + TinyML classifier
    if (rms > LEAK_RMS_THRESHOLD) {
        anomalyCounter++;
        if (anomalyCounter >= CONFIRM_CYCLES) {
            triggerShutoff();
        }
    } else {
        anomalyCounter = max(0, anomalyCounter - 1);
    }
}
