# P0.02 — ESP32/C++ compilation log

Recorded 2026-12-19. Arduino IDE 2.3.11; ESP32C3 Dev Module; ESP32 core 4.0.0; serial exercises use 115200 baud. Reported app partition capacity 1,310,720 B; reported static RAM capacity 327,680 B.

| Exercise | Flash (B) | Static RAM (B) | Evidence |
|---|---:|---:|---|
| Serial | 288217 | 14104 | Earlier compile; cleaned saved version needs re-verification |
| Blink | 309255 | 14596 | Earlier compile; cleaned saved version needs re-verification |
| RGB Blink | 309115 | 14596 | Earlier compile; cleaned saved version needs re-verification |
| Early millis exercise | 307265 | 14604 | Earlier iteration, not final multitask sketch |
| Multiple Task (final) | 310015 | 14628 | Final version compiled successfully (23% flash, 4% RAM) |

Four saved sketches are to be copied from the author's local files:

- `P0_02_Serial_Test/P0_02_Serial_Test.ino`
- `P0_02_Blink_Test/P0_02_Blink_Test.ino`
- `P0_02_RGB_Blink_Test/P0_02_RGB_Blink_Test.ino`
- `P0_02_Multiple_Task_Test/P0_02_Multiple_Task_Test.ino`

The first three were reconstructed and cleaned from prior learning records; verify those exact saved versions and record fresh compilation results. The final simulated wattmeter passed the current 12/12 static-review/compilation checklist; that is not a hardware score. Some supplementary questions were skipped. No physical device upload, timing measurement, LED operation or sensor measurement was verified in this phase.

