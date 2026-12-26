# System Architecture & Roadmap

## Signal Processing Pipeline

```text
[Piezo Contact Sensor] 
        │ (Analog Audio)
        ▼
[ESP32 12-bit ADC / I2S]
        │ (Time-Domain Buffer)
        ▼
[DSP Layer: Windowing + FFT]
        │ (Frequency Spectrum Features)
        ▼
[TinyML Classifier (TFLite Micro)]
        │ (Normal Flow vs. Leak Signature)
        ▼
[Decision & Debounce Engine] ──► [Relay / Solenoid Valve Shutoff]
        │
        ▼
[OLED Local Status + Optional Wi-Fi/MQTT Alert]
