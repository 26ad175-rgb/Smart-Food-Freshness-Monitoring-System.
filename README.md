# Smart Food Freshness Monitoring System

A sensor-based educational prototype that observes temperature, humidity and gas-sensor response around stored food. A microcontroller processes readings, displays a simple status through the Serial Monitor, and activates an LED/buzzer when an example threshold is crossed.

## Files
- `Smart_Food_Freshness.ino` – example Arduino sketch.
- `C_Code_Guide.pdf` – sketch and setup notes.
- `Project_Report.docx` – project report supplied by the team.
- `.gitignore` – ignores common temporary build files.

## Example hardware assumptions
The included sketch assumes an Arduino Uno:
- DHT11 DATA → D2
- MQ-series gas sensor analogue output → A0
- Buzzer → D8
- Status LED → D13

The report also allows an ESP32 and other sensor/display options. If your actual hardware differs, update the pin definitions and sensor configuration. Check module pinouts and voltage limits in the manufacturer datasheets.

## Arduino IDE setup
1. Install Arduino IDE.
2. Install the `DHT sensor library` and its required dependencies through Library Manager.
3. Open `Smart_Food_Freshness.ino`.
4. Select the correct board and port.
5. Verify wiring and voltage limits before powering the circuit.
6. Upload the sketch and open Serial Monitor at 9600 baud.
7. Allow the gas sensor to warm up as specified by its manufacturer. Calibrate and replace `GAS_WARNING_THRESHOLD` using your own test readings.

## Limitations and safety
This starter sketch uses an example gas threshold; temperature and humidity are displayed but do not establish freshness. MQ sensors respond to multiple gases and environmental factors. This prototype cannot detect all pathogens or toxins and cannot determine whether food is safe to eat. Food-specific calibration and validation against suitable reference methods are required. Protect electronics from moisture and keep them away from direct food contact.
