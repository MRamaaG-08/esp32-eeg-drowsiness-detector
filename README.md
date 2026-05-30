# Wireless EEG-Based Drowsiness Detection Headset

An embedded biomedical electronics proof-of-concept for detecting early drowsiness using frontal EEG activity. The prototype uses dry electrodes near the FP1/FP2 forehead positions, an AD8232 analog front-end for biopotential signal conditioning, and an ESP32 for local ADC sampling, smoothing, threshold comparison, and LED alert output.

> This repository documents an engineering prototype only. It is not a regulated medical device and should not be used for clinical diagnosis, surgical safety decisions, or patient-care decisions without formal validation and regulatory review.

## Project Overview

Healthcare staff working long shifts can experience fatigue, reduced attention, and slower reaction times. This project explores a low-cost wearable EEG headset concept that monitors prefrontal brain activity and triggers a local alert when the observed signal behavior crosses a calibrated drowsiness threshold.

The system is designed around edge processing: the ESP32 reads the conditioned analog EEG signal and makes a simple real-time decision without requiring a cloud service or external computer.

![Complete prototype setup](hardware/complete_system_setup.png)

## Repository Contents

- `hardware/`: hardware setup, architecture, and component information.
- `firmware/`: ESP32 firmware implementation and firmware notes.
- `results/`: experimental observations and waveform captures.
- `media/`: project demonstration video.
- `docs/`: supplementary technical documentation.

## Problem Statement

Surgeons, ICU staff, and other healthcare workers often operate in high-stress environments where fatigue may increase risk. Conventional fatigue monitoring methods such as camera-based eye tracking observe external behavior and can be intrusive or unsuitable in clinical workflows. EEG offers a direct physiological signal, but traditional EEG systems are expensive, wired, and time-consuming to set up.

This project investigates whether a compact, inexpensive EEG acquisition prototype can demonstrate real-time monitoring and threshold-based drowsiness indication using frontal EEG behavior.

## Objectives

- Acquire EEG-like biopotential signals from frontal electrode placements.
- Use the AD8232 module to amplify and condition low-amplitude signals.
- Sample the analog output using the ESP32 ADC.
- Apply lightweight smoothing suitable for edge processing.
- Detect drowsiness-related signal changes using a calibrated threshold.
- Trigger a visual LED alert when drowsiness conditions persist.
- Document the hardware, firmware, test procedure, and observed waveforms in a GitHub-ready form.

## Hardware Components

| Component | Purpose |
| --- | --- |
| ESP32 development board | ADC sampling, serial plotting, local decision logic, LED control |
| AD8232 analog front-end module | Biopotential signal amplification and conditioning |
| Dry electrodes / reusable snap electrodes | Non-invasive frontal signal pickup |
| Headband or strap | Wearable mounting for electrodes and wiring |
| LED and resistor | Local drowsiness alert indicator |
| 0.1 uF capacitor | Additional output-side noise smoothing near the AD8232 |
| Battery / regulated supply | Portable prototype power |
| Jumper wires / breadboard / small PCB | Prototype interconnection |

![Hardware setup](hardware/hardware_setup.png)

## System Architecture

```text
FP1 / FP2 / reference electrodes
            |
            v
AD8232 analog front-end
 amplification + signal conditioning
            |
            v
ESP32 ADC input, GPIO34
 sampling + moving-average filtering
            |
            v
Threshold-based drowsiness decision
            |
            v
LED alert output, GPIO26
```

The original reference sketch used GPIO34 for the AD8232 output, GPIO26 for LED alerting, serial output for the Arduino Serial Plotter, and a manually tuned threshold. The cleaned firmware in this repository keeps the same core architecture while adding startup calibration, a moving-average window, hysteresis, and sustained-detection timing.

## Working Principle

EEG activity changes with alertness. In general, active attention is associated with stronger beta activity, relaxed wakefulness with alpha activity, and drowsiness with increased theta-band behavior. The project focuses on frontal/prefrontal placements because they can be integrated into a headband and are relevant for monitoring fatigue-related changes.

The AD8232 output is sampled by the ESP32 as a 12-bit analog value. Because the firmware is intentionally lightweight, it does not implement a full spectral EEG pipeline. Instead, it demonstrates a practical edge-processing approximation:

1. Capture a baseline during an alert, eyes-open state.
2. Smooth the ADC signal with a moving average.
3. Estimate signal deviation from the calibrated baseline.
4. Compare the smoothed signal behavior against a tunable threshold.
5. Trigger the LED only when the drowsy condition persists for a short time.

## Electrode Placement

The prototype uses three contact points:

- `FP1`: left forehead input.
- `FP2`: right forehead or differential input.
- `Reference`: behind the ear, earlobe, or mastoid region.

The report and project notes describe FP1/FP2 as practical prefrontal locations for a headband-style device. Contact quality is important; dry electrodes may need firm placement or a light saline interface during bench testing.

## Signal Acquisition

The AD8232 module conditions weak biopotential signals and presents an analog output that the ESP32 can sample. The ESP32 reads this output on ADC1 GPIO34. Serial output is kept enabled so raw, filtered, baseline, and threshold values can be viewed in the Arduino Serial Plotter during calibration and testing.

Recommended wiring:

| AD8232 / Alert Signal | ESP32 Pin |
| --- | --- |
| AD8232 output | GPIO34 |
| LED alert | GPIO26 |
| AD8232 `LO+` | GPIO32, optional |
| AD8232 `LO-` | GPIO33, optional |
| GND | GND |
| 3.3 V output-compatible supply | 3.3 V |

## Signal Processing

The firmware uses:

- 100 Hz nominal sampling.
- Moving-average filtering over a short window.
- Startup baseline calibration while the user is alert.
- Threshold comparison against baseline-relative deviation.
- Hysteresis to reduce rapid LED flicker.
- Sustained detection timing to avoid triggering on single-sample noise.

This is intentionally simple and explainable for an embedded proof-of-concept. It does not claim medical-grade EEG classification.

## Drowsiness Detection Logic

The source-code screenshot showed a simple rule:

```text
if eegValue < threshold:
    LED on
else:
    LED off
```

The reconstructed firmware expands this into a more stable version:

```text
calibrate baseline while user is alert
read ADC from AD8232 output
smooth reading using moving average
compute deviation from baseline
if deviation remains above tuned threshold:
    turn LED on
else:
    turn LED off
```

The threshold must be tuned for each hardware build and electrode contact condition. The supplied sketch defaults are conservative starting points and should be adjusted using the Serial Plotter.

## Experimental Procedure

1. Assemble the headset and verify stable electrode contact.
2. Connect AD8232 output to ESP32 GPIO34 and LED alert to GPIO26.
3. Upload `firmware/esp32_drowsiness_detector.ino`.
4. Open the Arduino Serial Plotter at `115200` baud.
5. Keep eyes open and remain still during startup calibration.
6. Record alert/eyes-open waveform behavior.
7. Record eyes-closed/drowsy-state waveform behavior.
8. Compare raw and filtered signal traces.
9. Tune threshold constants if the LED does not respond consistently.

## Results

The supplied bench observations show visibly different waveform behavior between alert/eyes-open and eyes-closed states. The closed-eyes trial shows stronger drowsiness-related activity, while eyes-open/alert trials show comparatively lower activity in the monitored behavior. These observations support the prototype goal: demonstrating acquisition, plotting, filtering, and threshold-based alerting.

### Closed-Eyes / Drowsy-State Waveform

![Closed eyes waveform](results/waveform_closed_eyes_state.png)

### Eyes-Open Waveform

![Eyes open waveform](results/waveform_eyes_open_1_minute.png)

### Fully Alert-State Waveform

![Fully alert waveform](results/waveform_fully_alert_state.png)

### Raw vs Filtered Comparison

![Comparative waveform analysis](results/comparative_analysis_waveform.png)

## Demonstration Video

The supplied demonstration video is included at:

[media/class_testing_demo.mp4](media/class_testing_demo.mp4)

## Repository Structure

```text
.
|-- README.md
|-- LICENSE
|-- .gitignore
|-- docs/
|   |-- experimental_notes.md
|   |-- repository_audit.md
|   `-- technical_summary.md
|-- firmware/
|   |-- README.md
|   |-- esp32_drowsiness_detector.ino
|   `-- source_code_reference.png
|-- hardware/
|   |-- README.md
|   |-- complete_system_setup.png
|   `-- hardware_setup.png
|-- media/
|   |-- README.md
|   `-- class_testing_demo.mp4
`-- results/
    |-- README.md
    |-- comparative_analysis_waveform.png
    |-- waveform_closed_eyes_state.png
    |-- waveform_eyes_open_1_minute.png
    `-- waveform_fully_alert_state.png
```

## Limitations

- The prototype is not clinically validated.
- AD8232 is commonly used as an ECG front-end; EEG use here is experimental and educational.
- Dry electrodes are sensitive to contact pressure, skin condition, motion, and long-duration drift.
- Motion artifacts, facial muscle activity, and poor grounding can cause false triggers.
- The current firmware uses threshold logic, not a trained classifier.
- No large dataset, regulatory clearance, or diagnostic accuracy claim is included.

## Future Improvements

- Add a proper EEG analog front-end optimized for microvolt EEG signals.
- Add digital band-pass and notch filtering for theta-band estimation.
- Add IMU-based artifact rejection for head movement.
- Add BLE telemetry for optional monitoring dashboards.
- Add per-user calibration storage in non-volatile memory.
- Validate with a larger controlled dataset and formal experimental protocol.
- Explore lightweight classifiers only after collecting labelled, representative data.
