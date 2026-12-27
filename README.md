# Temperature Heater Controller

An Arduino-based heater controller that reads temperature from a 10 kΩ
NTC thermistor and switches the heater through a relay. The firmware uses a
60 °C target with 3 °C hysteresis, turns the heater off at 75 °C, and switches
it off if the sensor reading is invalid. The project includes the controller
PCB design and Arduino firmware.

## PCB

![3D view of the temperature heater controller PCB](assets/heat_controller.png)

## Schematic

![temperature heater controller schematic](assets/schematic.png)

## Firmware

The firmware is in `software/` and is configured for an Arduino Uno in
PlatformIO. It reports temperature and heater status over the serial port.
Review the wiring and safety requirements for your hardware before connecting
a heater; this project is a prototype, not a certified safety controller.
