---
tags:
  - equipment
item type: Module
description: AMS1117-5.0 fixed 5 V linear regulator board; board manufacturer/model unconfirmed
documentation:
  - "[AMS1117 datasheet (manufacturer datasheet copy)](https://www.hestore.eu/en/prod_getfile.php?id=16445)"
quantity: "1"
availability: Available, untested
---
## Notes

### Identification
The board carries a three-lead regulator marked **AMS1117 5.0 BWQ45** and blue PCB silkscreen that appears to read **YP-8**. The board has separate input and output pads labelled VIN and VOUT with polarity marks, plus small supporting components and an indicator LED. The module manufacturer is not identified. The trailing IC code **BWQ45** has not been decoded.

### IC reference specifications
The AMS1117-5.0 is a fixed **+5 V linear low-dropout regulator**. Datasheets for AMS1117-branded parts describe a maximum dropout around 1.3 V under specified higher-current test conditions. This is an IC-level reference, not a verified capability of this board. Its safe current, thermal performance, and input limits depend on the exact IC source and board layout; the board's printed **1.0 A** marking is not treated as a verified continuous-current rating.

This board is not a buck converter: it dissipates excess voltage as heat and needs sufficient input voltage above 5 V to regulate. It may have limited headroom as a two-cell Li-ion pack discharges, especially under load. The unit has not been tested.

A manufacturer datasheet copy is linked above; a local PDF could not be downloaded in this session.

### Photo
![[IMG_8505.JPG]]
