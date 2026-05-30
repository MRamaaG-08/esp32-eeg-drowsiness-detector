# Firmware

## Sketch

`esp32_drowsiness_detector.ino` is a reconstructed and cleaned ESP32 Arduino sketch based on the supplied source-code screenshot and project methodology.

## Defaults

| Setting | Value |
| --- | --- |
| AD8232 analog input | GPIO34 |
| LED alert output | GPIO26 |
| Serial baud rate | 115200 |
| Sampling interval | 10 ms |
| Nominal sample rate | 100 Hz |
| Startup calibration | 5 seconds |

## Serial Plotter Output

The sketch prints comma-separated traces:

```text
raw,filtered,baseline,deviation,threshold,alert
```

Use these traces to tune `DROWSY_DEVIATION_THRESHOLD`, `RELEASE_HYSTERESIS`, and `DROWSY_HOLD_TIME_MS`.

## Upload Notes

1. Open the sketch in Arduino IDE.
2. Select an ESP32 development board.
3. Confirm GPIO34 receives the AD8232 analog output.
4. Upload the sketch.
5. Open Serial Plotter at `115200` baud.

