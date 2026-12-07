# Contributing

For a circuit or firmware issue, include the Proteus or Keil version, the starting display state, the button sequence, and the expected and observed behavior. For a speed discrepancy, include both shaft angles and both simulation timestamps.

For a firmware change, rebuild the Keil project, replay the input schedule and run both Python checks described in the README. If a change affects motion, capture the affected steady-state shaft readings in Proteus. Explain which expected values changed and why. Submit the source and any updated, matching HEX together. Keep the project relative path to the HEX so a fresh clone opens directly in Proteus.
