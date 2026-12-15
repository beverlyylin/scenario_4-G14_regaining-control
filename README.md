# Scenario 4 – Regaining Control
**Module:** MPHY0010  
**Group:** 14  
**Academic Year:** 2026/2027  
**Status:** In development

## 1. Project Overview

This project aims to develop an assistive computer mouse controlled by surface electromyography (sEMG) signals for users with limited hand mobility.

The proposed system detects voluntary muscle contractions from a single arm and converts them into five mouse commands: left, right, up, down and left click.

The design aims to enable computer interaction without requiring a conventional mouse grip or large arm movements.

## 2. Design Objectives

- Acquire EMG signals from five muscle regions.
- Amplify, filter and rectify EMG signals.
- Enable four-directional cursor movement.
- Implement reliable single-click detection.
- Minimise crosstalk and unintended mouse commands.
- Incorporate a physical enable/disable switch.

## 3. Hardware Components

| Component | Function |
|---|---|
| Surface electrodes | EMG signal acquisition |
| INA129P | Instrumentation amplification |
| TL082 | Filtering and amplification |
| TL072 | Precision full-wave rectification |
| 1N4148 | Rectifier operation |
| BAT85 | Negative voltage clamping |
| Arduino Leonardo | Signal processing and mouse control |
| Physical switch | Enable and disable mouse commands |

## 4. Control Mapping

| Channel | Target Muscle | Mouse Command |
|---|---|---|
| A0 | Middle deltoid | Left click |
| A1 | Flexor carpi radialis | Left |
| A2 | Extensor carpi radialis | Right |
| A3 | Biceps brachii | Up |
| A4 | Triceps brachii (lateral head) | Down |

## 5. Software Design

The proposed software includes:

- Analogue signal acquisition
- Signal smoothing and normalisation
- Individual channel calibration
- Threshold-based contraction detection
- Directional movement classification
- Single-click detection
- Repeated-click protection
- Physical enable/disable control
## 6. Development Progress
- [x] Initial circuit design
- [x] Full-wave rectifier design
- [x] Initial click protection simulation
- [ ] Single-channel circuit verification
- [ ] EMG signal acquisition and calibration
- [ ] Single-channel click verification
- [ ] Two-channel movement verification
- [ ] Five-command integration
- [ ] Crosstalk assessment
- [ ] Final system validation

## 7. Safety and Testing

Initial testing uses simulated input signals and serial monitoring before enabling USB mouse commands. Human-connected testing requires laboratory approval and compliance with the relevant safety protocols.


## 8. Contributors

- Shuming ZHANG
- Stephen CHEN
- Beverly LIN

All group members will contribute to circuit design, Arduino programming, experimental testing and documentation.
