---
tags:
  - equipment
item type: Component
description: H7808A fixed 8 V positive linear voltage regulator in TO-220 package
documentation:
  - "[[H7808.pdf]]"
quantity: "1"
availability: Available, tested
---
## Notes

### Identification
The device marking reads **H 7808A**. Its three leads and metal mounting tab match the TO-220 package shown in the H7808A datasheet. The exact manufacturer is not independently confirmed from the part itself; the matching datasheet is published under Shantou Huashan Electronic Devices Co., Ltd.

### Datasheet reference
The H7808A is a fixed **8 V positive linear regulator**. Viewed from the marked front with the leads pointing down, the datasheet assigns pins left to right as **input, ground, output**. The datasheet describes output current above 1 A when adequate heatsinking is provided; this is a device-family specification, not a verified capability of this specimen under an arbitrary thermal setup. The datasheet lists a 35 V maximum input for output variants from 5 V to 18 V.

This is a linear regulator, so it can only regulate down from an input voltage sufficiently above 8 V; it cannot produce an 8 V output from the nominal 7.4 V robotics battery pack. The regulator was tested and is working. Check pin orientation and input/output voltage with the datasheet before wiring.

The datasheet source is linked above; a local PDF copy could not be downloaded in this session.

### Photo
![[IMG_8486.JPG]]
