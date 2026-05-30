# Technical Summary

## Source Basis

This repository was prepared from the supplied technical report, project explanation document, hardware photographs, waveform screenshots, source-code screenshot, and demonstration video. Only project-relevant engineering details were carried into the public documentation.

## Prototype Scope

The project is presented as an embedded systems and biomedical electronics proof-of-concept. It demonstrates:

- Frontal EEG-style signal acquisition using dry electrodes.
- Signal conditioning through an AD8232 analog front-end.
- ESP32 ADC sampling on GPIO34.
- Real-time serial monitoring through the Arduino Serial Plotter.
- Moving-average smoothing.
- Threshold-based drowsiness indication.
- LED alert output on GPIO26.

## Reconstructed Firmware Notes

The supplied source-code screenshot showed:

- `eegPin = 34`
- `ledPin = 26`
- `threshold = 1500`
- `Serial.begin(115200)`
- `analogRead(eegPin)`
- `Serial.println(eegValue)`
- LED enabled when the EEG value drops below the threshold.
- `delay(10)` for approximately 100 Hz sampling.

The repository firmware preserves the same hardware mapping and serial-plotting intent, but adds calibration, moving-average filtering, baseline-relative thresholding, hysteresis, optional lead-off checks, and sustained trigger timing.

## Detection Method

The firmware does not implement machine learning or clinical classification. The algorithm is deliberately simple:

1. Calibrate an alert-state baseline.
2. Sample the conditioned analog signal.
3. Smooth the ADC stream using a moving average.
4. Compare deviation from baseline to a tunable threshold.
5. Trigger the LED if the threshold condition remains active.

Thresholds must be tuned for each user, electrode condition, and hardware build.

## Evidence Files

- Hardware photographs are in `hardware/`.
- Waveform captures are in `results/`.
- Demonstration video is in `media/`.
- The original source-code screenshot is retained as `firmware/source_code_reference.png`.
- Original technical documents are retained in `docs/` for traceability.
