# Experimental Notes

## Test Setup

The prototype was evaluated through bench demonstrations and controlled eye-state trials. The ESP32 sampled the AD8232 analog output and streamed values to the Arduino Serial Plotter for live waveform observation.

## Trial States

- Eyes open / alert state.
- Eyes closed / drowsy-like state.
- Fully alert state after continued observation.
- Raw and filtered signal comparison.

## Interpreting the Captures

The supplied waveform screenshots show qualitative differences between alert and closed-eyes states. These differences are useful for demonstrating the acquisition and processing chain, but they are not sufficient for medical validation or accuracy reporting.

## Calibration Guidance

1. Start with stable electrode contact.
2. Keep the subject still during startup calibration.
3. Observe `raw`, `filtered`, `baseline`, `deviation`, `threshold`, and `alert` traces.
4. Adjust `DROWSY_DEVIATION_THRESHOLD` in the firmware for the hardware build.
5. Increase `DROWSY_HOLD_TIME_MS` if brief artifacts cause false alerts.
6. Increase `MOVING_AVERAGE_WINDOW` for smoother output, or decrease it for faster response.

## Known Sources of Error

- Loose electrode contact.
- Facial muscle activity.
- Head motion.
- Power-supply noise.
- Breadboard and jumper-wire pickup.
- Threshold drift between users.

