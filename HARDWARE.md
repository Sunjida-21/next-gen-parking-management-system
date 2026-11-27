# Hardware notes

Pin assignments taken from the supplied Arduino sketch. Verify against the actual prototype before use.

| Signal | Arduino Mega pin |
|---|---|
| Entry, authorization, exit, extra IR | 2, 3, 4, 7 |
| Entry, authorization, exit, extra servo | 16, 17, 18, 19 |
| Entry RFID SS / RST | 5 / 9 |
| Exit RFID SS / RST | 6 / 10 |
| Parking slot sensors 1–4 | 11, 12, 13, 14 |
| Buzzer | 8 |
| LCD I2C SDA / SCL | 20 / 21 |
| Mega hardware SPI MISO / MOSI / SCK | 50 / 51 / 52 |

The sketch treats LOW as sensor detection and uses 0°/90° servo positions. Confirm sensor polarity and safe mechanical travel. RC522 modules normally require 3.3 V power and compatible logic levels; do not apply 5 V signals without checking the module and using appropriate level shifting. Use a properly rated regulated supply for servos and common ground. Never connect the report's battery pack directly to low-voltage modules. Test with a small unloaded model, not a real vehicle barrier.

The report primarily specifies Mega 2560 but some later sections say Uno. This repository targets Mega 2560 based on the main hardware description and sketch pin assignments.
