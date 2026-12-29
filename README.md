# NFC Card Lite – PCB Business Card

A credit-card sized (85.6 × 54 mm) PCB business card with an **NFC tag** built around the
NXP **NTAG 5 link (NTP53321)**, an on-board **NFC antenna coil**, a QR code, and a back side
full of handy **electronics reference tables**. Designed in **KiCad 10**.

**<img src="docs/images/icons/world.svg" width="18" height="18" align="center" alt=""> Website:** https://justelectronicx.github.io/PCB-nfc-card/

<p align="center">
  <img src="docs/images/card-flip.gif" alt="NFC Card Lite 3D flip animation" width="720">
</p>

<!-- Add a real-life GIF here later, e.g. the LED lighting up when a phone taps the card:
<p align="center"><img src="docs/images/nfc-tap.gif" alt="Phone tapping the card" width="480"></p>
-->

## <img src="docs/images/icons/photo.svg" width="24" height="24" align="center" alt=""> Renders

| Front | Back |
|:---:|:---:|
| <img src="docs/images/front.png" alt="Front of the card" width="420"> | <img src="docs/images/back.png" alt="Back of the card" width="420"> |

<p align="center">
  <img src="docs/images/angle.png" alt="Angled 3D view of the card" width="720">
</p>

### Gerber layers

Every manufacturing layer, added one at a time – outline, bottom silkscreen, paste, mask and copper, then the top layers.

<p align="center">
  <img src="docs/images/gerber-layers.gif" alt="Gerber layers of the card being added one by one" width="900">
</p>

## <img src="docs/images/icons/sparkles.svg" width="24" height="24" align="center" alt=""> Features

**Front**
- Name, contact links and a QR code
- NFC antenna coil around the QR code – tap the card with a phone
- Centimetre and inch rulers along the edges

**Back – an engineer's pocket reference**
- **Wire gauge** holes: AWG 10 → 28
- **SMD R/C/L** package sizes: 2512 → 01005
- **Trace width** table (mil ↔ mm) and **pin pitch** samples (1.0 → 0.3 mm)
- **Test pad** sizes: 80 / 60 / 40 / 30 mil
- mm ↔ mil conversion table
- **Ohm's law** wheel (V, I, R, P)
- I²C test pads (SCL, VCC, SDA, GND) to talk to the NFC chip

## <img src="docs/images/icons/plug.svg" width="24" height="24" align="center" alt=""> Electronics

| Ref | Part | Purpose |
|---|---|---|
| U1 | NXP **NTP53321G0JTTZ** (NTAG 5 link, TSSOP-16) | NFC tag with I²C and energy harvesting (VOUT → VCC) |
| – | Copper coil on the PCB (between LA and LB) | 13.56 MHz NFC antenna |
| C1 | Tuning capacitor (optional, not fitted) | Antenna tuning |
| C2 | 220 nF | Decoupling on the harvested supply |
| D1 + R1 | Red LED + 100 Ω | Lights up from the phone's NFC field |

The resistors R2–R11, the test pads and the mounting holes are reference footprints only (not populated).

<img src="docs/images/icons/file-text.svg" width="18" height="18" align="center" alt=""> Schematic: [docs/PCB-nfc-card-schematic.pdf](docs/PCB-nfc-card-schematic.pdf)

## <img src="docs/images/icons/folder.svg" width="24" height="24" align="center" alt=""> Repository structure

```
├── hardware/            KiCad project (open PCB-nfc-card.kicad_pro)
│   └── lib/             Project libraries (NTP53321 symbol & footprint, AWG gauge holes)
├── firmware/            Arduino sketches to talk to the NTAG 5 over I²C
│   ├── i2c_scan/        Find the chip on the I²C bus
│   ├── ntag5_read_eh/   Read the energy-harvesting configuration
│   └── ntag5_write_eh/  Write the energy-harvesting configuration
└── docs/                Website (GitHub Pages), images and schematic PDF
```

## <img src="docs/images/icons/tools.svg" width="24" height="24" align="center" alt=""> Open the design

1. Install [KiCad 10](https://www.kicad.org/download/) or newer.
2. Open `hardware/PCB-nfc-card.kicad_pro`.
3. All custom libraries are inside `hardware/lib/` and are linked with `${KIPRJMOD}`, so nothing else needs to be installed.

## <img src="docs/images/icons/building-factory-2.svg" width="24" height="24" align="center" alt=""> Manufacturing notes

- Board: 2 layers, **0.8 mm** thick, 85.6 × 54 mm (ID-1 card size)
- All components are on the **bottom** side
- Generate Gerbers, drill files, BOM and pick-and-place from KiCad (**File → Fabrication Outputs**)

## <img src="docs/images/icons/heart-handshake.svg" width="24" height="24" align="center" alt=""> Sponsor

This project is sponsored by **[PCBWay](https://pcbway.com/g/NxIZvS)**. Thank you for the support and the quick delivery!

New to PCBWay? Sign up with my referral link and get **$5 of New User Free Credit**:
**https://pcbway.com/g/NxIZvS**

<sub>This is a referral link: I may receive a coupon or a commission when you order through it.</sub>

## <img src="docs/images/icons/bulb.svg" width="24" height="24" align="center" alt=""> Inspiration & References

This card was inspired by these PCB business card projects – thank you for sharing your work:

- **Anthony Kouttron** – PCB Business Card with QR and NFC
  GitHub: [anthonykouttron/pcb-business-card-qr-nfc](https://github.com/anthonykouttron/pcb-business-card-qr-nfc)
- **Scott Atkins** – PCB Card
  GitHub: [kins-dev/PCB-Card](https://github.com/kins-dev/PCB-Card)
- **Marcus Lechner** – Lechnology PCBA Business Card
  GitHub: [marcuslechner/PCBA_Business_Card](https://github.com/marcuslechner/PCBA_Business_Card)

### Useful documents & tools
- [NXP NTP53x2 (NTAG 5 link) datasheet](https://www.nxp.com/docs/en/data-sheet/NTP53x2.pdf)
- [NXP AN12380 – NTAG 5 antenna design guide](https://www.nxp.com/docs/en/application-note/AN12380.pdf)
- [Planar coil inductance calculator – Circuits.dk](https://www.circuits.dk/calculator_planar_coil_inductor.htm)
- [Interactive HTML BOM plugin for KiCad](https://github.com/openscopeproject/InteractiveHtmlBom)
- [Tabler Icons](https://tabler.io/icons) – icons used in this README (MIT license)

## <img src="docs/images/icons/user.svg" width="24" height="24" align="center" alt=""> Author

**Dhaivat Joshi** – Embedded firmware & PCB design
[GitHub](https://github.com/Dhaivatjoshi) · [Linktree](https://linktr.ee/dhaivatjoshi) · [JustElectronicX](https://linktr.ee/JustElectronicX)

## <img src="docs/images/icons/license.svg" width="24" height="24" align="center" alt=""> License

**Free for personal, non-commercial use. Commercial use and selling are not allowed.**

| You can | You cannot |
|---|---|
| Use the design files and firmware for your own personal projects | Sell the card, the boards, kits or the design files |
| Modify the design and make your own version | Use the design, or a modified version, in a business or paid product or service |
| Share it for free, with credit and under the same license | Remove the credit or share it under a different license |

If you share the project or your modified version, please credit **Dhaivat Joshi (JustElectronicX)**, link back to this repository and say what you changed.

For commercial use, please [contact me](https://linktr.ee/dhaivatjoshi) for permission first.

This is a short summary. The full terms are in the
[Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International License](http://creativecommons.org/licenses/by-nc-sa/4.0/) – see [LICENSE](LICENSE).
Third-party parts, such as the Tabler icons (MIT), keep their own licenses.
