# Robotics Lab Notes

A practical notebook for learning robotics through experiments.

- [[Experiments.base]] — link to experiments and findings
- [[Circuits and wiring diagrams.base]] - browse and add circuits to test
- [[Equipment inventory.base]] — browse and add parts and instruments
- [[Formulae]] — study and add theory and equations
- [[C++ (Arduino) notes]] - study and collect programming tips

## Line Follower Robot - Next Project steps

- [ ] **Finish motor profiling**: test both motors in both polarities, directly from the bench supply. Keep direct-motor tests at or below the motor’s 6 V rating, and record startup and running behavior separately.
- [ ] **Establish a single-motor driver baseline**: use the L298N and Arduino, recording the supply voltage and the voltage across the motor. Your first test already established that it works; this step can be a more systematic, instrumented repeat.
- [ ] **Compare logic-power arrangements**: compare the L298N board’s onboard 5 V regulator with the Arduino’s 5 V rail, holding the motor and other conditions constant. Start at nominal battery voltage; add full-charge and a lower bench-supply profile if those results will affect your power choice.
- [ ] **Choose and validate the battery power arrangement**: simulate the intended battery range on the bench, then test the actual pack once its protection and appropriate lower-voltage limit are clear. Treat 6.4 V as a possible test point, not an assumed safe cutoff.
- [ ] **Check driver capacity before adding the second motor**. The motor datasheet’s stated stall current is above the L298N’s stated per-channel current rating. That makes the current and thermal margin an important design question before testing two motors.
- [ ] **Add the second motor and test differential steering**.
- [ ] **Build and test the line-following function**: install the line sensor and tune the behavior on the assembled chassis.
- [ ] **Add optional features**: sonar, a servo, and remote control can follow as separate extensions. IR and Bluetooth are alternative control projects.

Keep Python data processing as a support task for when you’re collecting data worth analyzing, rather than making it a prerequisite for the robot.
## Obsidian Notes

- **To create a new note**: create a new note in the relevant folder (experiment, equipment, circuit) then cmd + P and "Templates: Insert template"
- **To write a formula:** Obsidian supports equations between `$...$` (inline) or `$$...$$` (display). No extra plugins are needed. 
- **To add an image to a note**: Don't paste images into the .md files as it makes them less portable - put photographs in ` Attachments` and link to them instead. Embed a photograph in a note with `![[filename.jpg]]`.


