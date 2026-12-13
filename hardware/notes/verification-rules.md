# Verification rules for later bring-up

These rules are approved clarifications for future task acceptance. They are not results. Nothing in this file has been measured.

Electrical checks happen in the bring-up task for that interface. Final assembly records arrangements that were already validated.

Each hardware task checks what applies to that circuit: supply voltage, logic levels, common reference, GPIO voltage and current limits, supply capacity, polarity, switching behaviour, protection, USB power versus an external supply, and temperature where a part can overheat. A generic product title is not evidence of compatibility. The ESP32 is protected during experiments. Interfaces are proven alone before they are combined.

## Nextion logic levels

Do this before the Nextion UART is connected to the ESP32. A logic-level converter is added only when the measurements show it is required.

- Verify the Nextion TX output voltage from manufacturer documentation and measurement.
- Verify the ESP32 RX input voltage limits and switching thresholds.
- Verify the Nextion RX input thresholds against the ESP32 TX output specifications.
- Establish the common signal reference.
- Confirm the interface is safe, then connect it.

Measuring the voltage present on an RX pin does not, by itself, establish logic-level compatibility. A device's supply voltage is not assumed to be its communication logic voltage.

If the interface is not safe, the UART stays disconnected. The measurement is the result of that step, and any level shifter is a proposal for approval.

## Environmental sensor

A reading that changes when the sensor is warmed shows that communication and the sensor element are responding. It does not, by itself, prove accuracy or correct decoding.

During sensor integration:

- Identify the actual protocol.
- Verify communication settings.
- Verify register addresses and data representation where the protocol has them.
- Verify scaling and engineering units.
- Confirm that decoded readings are plausible.
- Compare readings with a suitable known reference where that is practical.
- Verify that communication failure is detected.

Successful communication is not proof that the numbers are the right engineering values.

If the protocol is an established one, such as Modbus RTU, a suitable library is assessed before a custom parser is recommended. See [../../docs/architecture/decisions.md](../../docs/architecture/decisions.md).
