/*
  Wireless EEG-Based Drowsiness Detection Headset

  Hardware:
    - ESP32 development board
    - AD8232 analog front-end output connected to GPIO34
    - LED alert connected to GPIO26 through a current-limiting resistor
    - Optional AD8232 lead-off pins connected to GPIO32 and GPIO33

  Method:
    - Calibrate a baseline during an alert, eyes-open state
    - Sample the AD8232 analog output at about 100 Hz
    - Smooth the signal with a moving average
    - Compare baseline-relative deviation against a tunable threshold
    - Trigger the LED when the condition persists long enough to avoid spikes

  This sketch is a proof-of-concept. It is not medical-grade firmware.
*/

const int EEG_PIN = 34;
const int LED_PIN = 26;

// Optional AD8232 lead-off pins. Set USE_LEAD_OFF_PINS to false if not wired.
const bool USE_LEAD_OFF_PINS = false;
const int LEAD_OFF_PLUS_PIN = 32;
const int LEAD_OFF_MINUS_PIN = 33;

const unsigned long SAMPLE_INTERVAL_MS = 10;      // ~100 Hz
const unsigned long CALIBRATION_TIME_MS = 5000;   // keep eyes open and stay still
const unsigned long DROWSY_HOLD_TIME_MS = 750;    // condition must persist

const int MOVING_AVERAGE_WINDOW = 20;

// Tune this after observing Serial Plotter values. Larger values reduce sensitivity.
const int DROWSY_DEVIATION_THRESHOLD = 180;
const int RELEASE_HYSTERESIS = 40;

int samples[MOVING_AVERAGE_WINDOW];
int sampleIndex = 0;
long sampleSum = 0;
bool bufferFilled = false;

int baseline = 0;
bool drowsyState = false;
unsigned long drowsyStartTime = 0;
unsigned long lastSampleTime = 0;

int readSmoothedEeg();
void calibrateBaseline();
bool leadsDisconnected();

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (USE_LEAD_OFF_PINS) {
    pinMode(LEAD_OFF_PLUS_PIN, INPUT);
    pinMode(LEAD_OFF_MINUS_PIN, INPUT);
  }

  analogReadResolution(12);
  analogSetPinAttenuation(EEG_PIN, ADC_11db);

  for (int i = 0; i < MOVING_AVERAGE_WINDOW; i++) {
    samples[i] = 0;
  }

  calibrateBaseline();

  Serial.println("raw,filtered,baseline,deviation,threshold,alert");
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleTime < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleTime = now;

  if (leadsDisconnected()) {
    digitalWrite(LED_PIN, LOW);
    drowsyState = false;
    Serial.println("0,0,0,0,0,0");
    return;
  }

  int rawValue = analogRead(EEG_PIN);
  int filteredValue = readSmoothedEeg();

  // Threshold logic is baseline-relative so the sketch can adapt to each
  // electrode fit, skin contact condition, and AD8232 output offset.
  int deviation = abs(filteredValue - baseline);

  bool aboveDrowsyThreshold = deviation >= DROWSY_DEVIATION_THRESHOLD;
  bool belowReleaseThreshold = deviation < (DROWSY_DEVIATION_THRESHOLD - RELEASE_HYSTERESIS);

  // The LED is latched only after the threshold remains active for a short
  // hold time. This reduces alerts from isolated ADC spikes or motion noise.
  if (aboveDrowsyThreshold) {
    if (drowsyStartTime == 0) {
      drowsyStartTime = now;
    }

    if (now - drowsyStartTime >= DROWSY_HOLD_TIME_MS) {
      drowsyState = true;
    }
  } else if (belowReleaseThreshold) {
    drowsyStartTime = 0;
    drowsyState = false;
  }

  digitalWrite(LED_PIN, drowsyState ? HIGH : LOW);

  Serial.print(rawValue);
  Serial.print(',');
  Serial.print(filteredValue);
  Serial.print(',');
  Serial.print(baseline);
  Serial.print(',');
  Serial.print(deviation);
  Serial.print(',');
  Serial.print(DROWSY_DEVIATION_THRESHOLD);
  Serial.print(',');
  Serial.println(drowsyState ? 1 : 0);
}

int readSmoothedEeg() {
  int newSample = analogRead(EEG_PIN);

  // Moving-average filter: replace the oldest sample with the newest sample
  // and divide by the active window size. This smooths high-frequency jitter
  // while keeping the computation light enough for ESP32 edge processing.
  sampleSum -= samples[sampleIndex];
  samples[sampleIndex] = newSample;
  sampleSum += newSample;

  sampleIndex++;
  if (sampleIndex >= MOVING_AVERAGE_WINDOW) {
    sampleIndex = 0;
    bufferFilled = true;
  }

  int divisor = bufferFilled ? MOVING_AVERAGE_WINDOW : sampleIndex;
  if (divisor == 0) {
    divisor = 1;
  }

  return sampleSum / divisor;
}

void calibrateBaseline() {
  Serial.println("Calibrating baseline. Keep eyes open and remain still.");

  unsigned long startTime = millis();
  unsigned long lastReadTime = 0;
  long calibrationSum = 0;
  int calibrationCount = 0;

  // Baseline calibration captures the user's alert-state ADC level. Run this
  // with stable electrode contact before comparing drowsiness deviations.
  while (millis() - startTime < CALIBRATION_TIME_MS) {
    unsigned long now = millis();
    if (now - lastReadTime >= SAMPLE_INTERVAL_MS) {
      lastReadTime = now;
      int value = readSmoothedEeg();
      calibrationSum += value;
      calibrationCount++;
    }
  }

  if (calibrationCount > 0) {
    baseline = calibrationSum / calibrationCount;
  } else {
    baseline = analogRead(EEG_PIN);
  }

  Serial.print("Baseline=");
  Serial.println(baseline);
}

bool leadsDisconnected() {
  if (!USE_LEAD_OFF_PINS) {
    return false;
  }

  return digitalRead(LEAD_OFF_PLUS_PIN) == HIGH || digitalRead(LEAD_OFF_MINUS_PIN) == HIGH;
}
