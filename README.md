# Acoustic Water Leak Detector (Edge AI / TinyML)

An open-source, low-cost, offline-first water leak detection system designed for resource-constrained and water-scarce regions.

## Overview
Commercial acoustic leak detection systems are often proprietary and expensive. This project provides a reproducible, sub-$50 hardware and firmware blueprint built on the **ESP32**, utilizing **Digital Signal Processing (FFT)** and lightweight **TinyML** models to distinguish normal pipe flow from acoustic leak signatures in real time.

## Planned Architecture
- **Hardware:** ESP32, contact piezo/acoustic sensor, and solenoid valve control.
- **DSP & Edge AI:** Real-time audio sampling, FFT feature extraction, and quantized anomaly classification running directly on-device.
- **Alerts & Logging:** Local offline shutoff trigger with optional dashboard notifications.

## Status
Currently in active development as a Smart Systems Engineering capstone project. Schematics, BOM, datasets, and firmware will be published here under the MIT License.
