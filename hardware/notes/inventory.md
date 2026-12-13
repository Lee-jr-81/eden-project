# Hardware inventory

Parts named for first experiments. Availability here means the project intends to start with these parts. It does not mean electrical compatibility, pinout, protocol, or ratings have been verified.

No pin is assigned. No protocol is identified. No replacement part is selected.

Compatibility is established in the bring-up task for that interface, from manufacturer documentation and measurement. Rules for those checks: [verification-rules.md](verification-rules.md).

| Part | Role | Status |
| --- | --- | --- |
| ELEGOO ESP32 development board | Controller | On hand for experiments. Board variant, USB-UART chip, flash size, and safe pins are not identified. |
| ESP32 screw-terminal breakout | Mounting and wiring | On hand for experiments. Pin mapping is not verified. |
| Nextion Basic NX4827T043, 4.3 inch | Sole Version 1 HMI | On hand for experiments. Logic levels are not verified. Do not connect the UART until [verification-rules.md](verification-rules.md) is satisfied. |
| RS485 temperature and humidity sensor | Environmental sensing | On hand for experiments. Manufacturer, protocol, baud, address, registers, scaling, and supply are not identified. |
| TTL-to-RS485 transceiver | Sensor bus interface | Described as a 3.3 V TTL module. That description is not a measured confirmation of pinout, direction control, or logic levels. |
| DS3231 real-time clock module | Battery-backed time | On hand for experiments. Supply range, I²C address, pull-ups, and battery charge circuit are not verified. |
| CCT COB LED strip | Warm and cool white lighting | Described as a 5 V strip. Voltage, channel arrangement, polarity, and current are not measured. Colour temperature remains a Version 1 requirement either way. |
| HW-548 MOSFET PWM module | Switching the LED channels | On hand for experiments. Gate drive, high-side or low-side behaviour, current rating, and a usable PWM frequency are not verified. |
| Mean Well HDR-60-24 | DIN-rail supply | Named as the intended supply. Datasheet ratings are not copied here as project measurements. |
| 24 V to 5 V DC-DC converter | Low-voltage rail | On hand for experiments. Current rating and the loads it must feed are not verified. |

`hardware/wiring/` and `hardware/datasheets/` are created when a checked diagram or a datasheet the project may store actually exists.
