# ESP32 Local Web Motor Control

> A modular ESP32-based motion control platform with a responsive local web interface.

---

## Overview

This project is a modular motion control framework built around the ESP32. It began as a simple web-controlled DC motor controller and is being designed to grow into a reusable platform supporting encoder feedback, PID control, persistent configuration, OTA firmware updates, and additional motor types.

The project is also a learning exercise in professional embedded software development using Git, GitHub, PlatformIO, and modern engineering practices.

---

## Current Features

- ESP32 firmware
- Local web interface
- PWM motor control
- MotionController abstraction
- Configurable Wi-Fi credentials
- PlatformIO development environment
- Professional Git workflow

---

## Planned Features

- Encoder feedback
- Closed-loop PID control
- Motion profiles
- Save configuration to flash
- OTA firmware updates
- REST API
- User authentication
- Multiple motor support

---

## Hardware

| Component | Status |
|-----------|--------|
| ESP32-WROOM-32 | ✅ |
| HW-039 Motor Driver | ✅ |
| DC Gear Motor | ✅ |
| Encoder | Planned |

---

## Software Stack

- C++
- ESP32 Arduino Framework
- PlatformIO
- VS Code
- Git & GitHub

---

## Repository Structure

```text
data/       Web interface files
docs/       Project documentation
hardware/   Schematics and wiring
images/     Screenshots and diagrams
include/    Header files
lib/        Reusable libraries
src/        Firmware source
test/       Unit tests
```

---

## Documentation

Project documentation is located in the `docs/` directory.

---

## Roadmap

See `docs/Roadmap.md`

---

## Version

Current Version: **v0.1.0**

Status: **Active Development**

---

## Author

Robert Vanleer