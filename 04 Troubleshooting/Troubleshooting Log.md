# Troubleshooting Log

| Date | Symptom | Check / change | Result | Lesson |
|---|---|---|---|---|
| 2026-11-28 | Lights did not come on with bench supply alone; supply appeared to draw no current | Connected USB power to Arduino | Lights came on | In this configuration, motor power and logic power have separate sources |
| 2026-11-28 | Motor did not run after upload | Secured a loose connection | Motor ran | Check connections before changing working code |

## Useful checks
- Disconnect power before changing wiring.
- Check that the intended sketch uploaded to the intended board.
- Check supply voltage, current limit and connections.
- Check that the Arduino and driver share a ground reference.
- Verify the actual module’s jumper configuration and terminal labels.
- Change one thing at a time; record unsuccessful checks too.
