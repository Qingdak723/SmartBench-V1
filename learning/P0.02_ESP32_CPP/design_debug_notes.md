# P0.02 — Design and debugging notes

## Concepts studied

Arduino setup/loop, functions, C++ types, scope and storage duration, const/static, pass by value/reference; UART 8N1, baud rate and throughput; GPIO, external LED, addressable RGB; millis(), unsigned rollover, independent scheduling, task ordering, shared data, blocking, utilization and micros() profiling.

## Simulated wattmeter exercise

The exercise generates a fixed 5.0 V and a simulated current from integer steps 0–10 (0.0–1.0 A) and calculates P = VI. The simulated current range is NOT a permitted physical current range; final hardware is limited to 250 mA.

| Task | Period | Method |
|---|---:|---|
| Simulated sampling | 100 ms | C |
| Serial output | 1000 ms | A |
| Simulated OLED output | 500 ms | A |
| GPIO4 LED toggle | 250 ms | A |

Independent task conditions and previous timestamps, persistent static local data, function parameter passing and sampling before output maintain a consistent snapshot. GPIO4 was selected for an external ordinary LED in the exercise; GPIO8 was the board's intended addressable RGB pin, both awaiting physical verification. Neither defines the final PCB pin map.

- A: reset the scheduling reference to current time; can drift.
- B: advance by the nominal period and catch up; can increase load.
- C: preserve nominal schedule and skip missed periods; cannot recover historical samples.
- Use unsigned elapsed subtraction to handle timer rollover.

## Debugging record

| Symptom or issue | Fix/lesson |
|---|---|
| Power variable shadowing | Remove repeated local float declaration; update intended variable |
| printf mistakes | Use valid format specifiers such as %.2f with matching arguments; write units as text |
| GPIO setup | Separate pinMode(pin, OUTPUT) from digitalWrite(pin, LOW) |
| Timer and state lifetime | Refresh current time each loop; preserve previous timestamps and LED state |
| Float accumulation reset | Use integer steps and convert to floating point |

Next: replace simulated values and display with real INA219/SSD1306 drivers, verify physical GPIO and timing, measure jitter/execution time and implement the final 2 Hz sampling requirement.

