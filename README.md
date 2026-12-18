# Scenario 4 – Regaining Control
**Module:** MPHY0010  
**Group:** 14  
**Academic Year:** 2026/2027  


# Scenario 4 – Regaining Control

**MPHY0010 – Group 14**  
University College London (UCL)  
Biomedical Engineering

## 1. Project Overview

This project aims to develop an assistive mouse control system for a client who has no hand and limited arm movement but retains voluntary muscle control.

Surface electromyography (sEMG) is used to detect muscle contractions from a single arm. The signals are amplified, filtered, rectified and smoothed before being processed by an Arduino Leonardo.

Our prototype uses three active EMG channels to provide the following functions:

- Single left click
- Left cursor movement
- Right cursor movement
- Mouse button hold
- Drag and drop

Different contraction intensities and durations are used to distinguish clicking from dragging without requiring an additional EMG channel.

## 2. Software Development

The control system was developed in three stages.

| Stage | Function | Description |
|---|---|---|
| 1 | Single-channel click | Detects muscle activation and generates a single left click |
| 2 | Two-channel movement | Controls horizontal cursor movement using two muscle groups |
| 3 | Hold and drag | Combines clicking, horizontal movement and drag control using three active channels |

Separate Arduino sketches allow individual functions to be tested before integration.

## 3. Hardware and Software

### Hardware

- Arduino Leonardo
- NI myDAQ
- Surface EMG electrodes
- INA129P instrumentation amplifier
- TL082 operational amplifiers
- Diodes marked 350x
- Resistors and capacitors
- Breadboards and connecting wires
- Isolated power supply

### Software

- Arduino IDE
- Arduino Mouse library (Mouse.h)
- NI ELVISmx Oscilloscope
- GitHub for version control

## 4. Analogue Signal Processing

The EMG signals pass through several analogue processing stages before being sampled by the Arduino.

| Stage | Function |
|---|---|
| Instrumentation amplifier | Amplifies weak differential EMG signals |
| High-pass filter | Reduces DC offsets and low-frequency motion artefacts |
| Non-inverting amplifier | Provides additional signal amplification |
| Low-pass filter | Attenuates high-frequency noise |
| Full-wave rectifier | Converts both halves of the waveform into a positive output |
| RC smoothing | Reduces fluctuations in the rectified signal |
| Analogue-to-digital converter | Converts the conditioned voltage into digital values |

### Circuit Test Points

| Test Point | Description |
|---|---|
| TP1 | Instrumentation amplifier output |
| TP2 | Second amplification stage output |
| TP3 | Low-pass filtered signal before rectification |
| TP4 | Rectified output with smoothing in the revised circuit |

During development, the feedback resistor R7 was increased from 47 kΩ to 100 kΩ to improve signal amplification.

A 4.7 µF capacitor was added at TP4 to smooth the rectified signal. An additional 4.7 kΩ series resistor connects the smoothed output to the white output lead.

## 5. EMG Channel Allocation

Three analogue inputs are actively sampled in the integrated Arduino sketch.

| Arduino Input | Muscle Group | Intended Activation | Mouse Command |
|---|---|---|---|
| A0 | Wrist extensors | Wrist extension | Click, hold and drag |
| A1 | Biceps brachii | Elbow flexion | Move left |
| A2 | Triceps brachii | Elbow extension | Move right |

A3 and A4 are unused in the current implementation. Cursor movement is restricted to the horizontal axis.

## 6. Control Parameters

The Arduino Leonardo uses a 10-bit ADC, providing digital readings between 0 and 1023.

The following parameters are used in the integrated hold-and-drag sketch.

| Parameter | Value | Purpose |
|---|---|---|
| Click threshold | 150 | Detects stronger muscle activation |
| Drag threshold | 15 | Detects sustained lower-intensity activation |
| Left threshold | 45 | Activates left movement |
| Right threshold | 20 | Activates right movement |
| Hold duration | 600 ms | Activates or releases drag mode |
| Click duration | 80 ms | Controls the duration of a normal click |
| Reset duration | 100 ms | Prevents repeated activation |
| Sampling window | 10 ms | Records the peak ADC value |
| Required windows | 2 | Rejects isolated click detection spikes |
| Movement step | 5 | Controls horizontal cursor movement |
| Serial baud rate | 115200 | Enables real-time monitoring |

The threshold values are expressed in ADC counts and can be adjusted according to the measured EMG signals of each user.

## 7. Mouse Control Logic

### 7.1 Peak Detection

The Arduino continuously samples the three active analogue inputs.

The maximum ADC value from each channel is recorded within a 10 ms window. These peak values are compared with their corresponding thresholds to determine the intended mouse command.

### 7.2 Single Left Click

A left click is generated when the A0 peak exceeds 150 ADC counts for two consecutive sampling windows, provided that the system is armed and drag mode is inactive.

The mouse button is automatically released after 80 ms, even if the muscle remains contracted.

A re-arming mechanism prevents repeated clicks during sustained muscle activation. The A0 signal must return to 15 ADC counts or below for 100 ms before another gesture can be recognised.

### 7.3 Horizontal Cursor Movement

The A1 and A2 channels independently control horizontal cursor movement.

| A1 Activation | A2 Activation | Cursor Response |
|---|---|---|
| Inactive | Inactive | Stationary |
| Active | Inactive | Move left |
| Inactive | Active | Move right |
| Active | Active | Stationary |

Opposing commands cancel each other out to prevent ambiguous cursor movement.

The cursor moves by five relative movement units per update while the corresponding channel remains active.

Cursor movement is temporarily disabled during an ordinary 80 ms click to prevent unintended dragging.

### 7.4 Hold and Drag

The hold-and-drag function uses the same EMG channel as the single-click function.

The system distinguishes between clicking and dragging using the amplitude and duration of muscle activation.

| A0 Peak Value | Duration | Response |
|---|---|---|
| 0–15 | At least 100 ms | Re-arm gesture detection |
| 16–150 | Less than 600 ms | No completed hold gesture |
| 16–150 | At least 600 ms | Toggle drag mode |
| Above 150 | Two consecutive windows | Single left click when drag mode is inactive |

To perform a drag-and-drop operation:

1. Maintain a moderate muscle contraction within the drag threshold range for 600 ms.
2. The Arduino presses and holds the left mouse button.
3. Relax the clicking muscle while maintaining drag mode.
4. Activate A1 or A2 to move the selected object.
5. Perform another valid 600 ms hold gesture to release the object.

The built-in LED indicates whether drag mode is active.

| LED State | System Status |
|---|---|
| ON | Drag mode active |
| OFF | Drag mode inactive |

This toggle-based approach allows the user to relax the clicking muscle while moving an object, reducing the need for sustained muscle contraction.

## 8. Serial Control and Monitoring

The integrated sketch starts with mouse control disabled to prevent unintended cursor movement or clicking during initialisation.

The following commands can be entered through the Arduino Serial Monitor.

| Command | Function |
|---|---|
| `g` | Enable mouse control |
| `x` | Release the mouse button and pause control |

The Serial Monitor displays the following information.

| Output | Description |
|---|---|
| C | A0 click and drag channel peak |
| L | A1 left movement channel peak |
| R | A2 right movement channel peak |
| U | Unused vertical movement channel |
| D | Unused vertical movement channel |
| E | Mouse control enabled status |
| Drag | Drag mode status |
| Arm | Gesture detection readiness |
| H | Drag threshold |
| T | Click threshold |

The monitoring function supports threshold calibration and identification of unintended muscle activation.

## 9. Running the Integrated Sketch

1. Open the integrated `.ino` file in the Arduino IDE.
2. Select Arduino Leonardo as the target board.
3. Select the corresponding serial port.
4. Verify and upload the sketch using controlled simulated inputs.
5. Open the Serial Monitor at 115200 baud.
6. Observe the resting and active ADC readings.
7. Adjust the thresholds where necessary.
8. Send `g` to enable mouse control.
9. Test clicking, horizontal movement and dragging individually.
10. Send `x` to release the mouse button and pause control.

Drag mode remains active until another valid hold gesture is detected or mouse control is paused.

## 10. Testing and Evaluation

The prototype was developed in stages to evaluate individual hardware and software functions.

The main testing objectives include:

- Verification of signal amplification and filtering.
- Verification of full-wave rectification.
- Reduction of 50 Hz mains interference.
- Comparison of resting and active EMG signals.
- Prevention of duplicate clicks.
- Verification of horizontal cursor movement.
- Differentiation between clicking and holding.
- Verification of drag activation and release.
- Assessment of muscle cross-talk.

During the recorded single-channel click demonstration, no duplicate clicks were observed during sustained muscle contraction.

## 11. Safety Considerations

This prototype was developed for educational purposes within a supervised laboratory environment.

- Use simulated signals during initial circuit testing.
- Obtain laboratory staff approval before human EMG recordings.
- Use an approved electrical isolation system.
- Verify that the conditioned signal remains within the Arduino input voltage range.
- Disconnect the laptop charger during human EMG recordings.
- Disconnect electrodes before modifying the circuit.
- Stop testing immediately if any discomfort or unusual sensation occurs.

## 12. Version Control

GitHub is used to maintain the development history of the Arduino programs and facilitate collaboration between group members.

Individual sketches are maintained for different development stages, allowing modifications to be tracked and previous versions to be reviewed throughout the project.
## Contributors

- Shuming ZHANG
- Stephen CHEN
- Beverly LIN

All group members will contribute to circuit design, Arduino programming, experimental testing and documentation.
