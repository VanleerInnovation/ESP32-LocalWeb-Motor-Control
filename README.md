# ESP32 Local Web Motor Control

An ESP32-based motor control framework featuring a responsive web interface for controlling DC motors with smooth motion profiles. The long-term goal is to create a modular motion control platform supporting encoder feedback, PID control, persistent configuration, OTA updates, and multiple motor types.

---

## Current Features

- ESP32 firmware using PlatformIO
- Local web interface
- PWM motor control
- Motion controller abstraction
- Configurable Wi-Fi credentials
- Git-based development workflow

---

## Planned Features

- Encoder feedback
- PID position and speed control
- Motion profiles
- Configuration storage
- OTA firmware updates
- REST API
- Authentication
- Multiple motor support

---

## Hardware

- ESP32-WROOM-32
- HW-039 H-Bridge (development)
- DC Gear Motor
- Incremental Encoder (planned)

---

## Software

- C++
- PlatformIO
- VS Code
- Git
- GitHub

---

## Repository Structure

```text
src/        Firmware source
include/    Header files
lib/        Reusable libraries
data/       Web interface
docs/       Project documentation
hardware/   Wiring and hardware
images/     Screenshots and diagrams
```

---

## Documentation

Documentation is located in the `docs` folder.

---

## Roadmap

See `docs/Roadmap.md`

---

## Status

Current Version: **v0.1.0**

Project Status: **Active Development**