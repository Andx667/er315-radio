# Research

What the ER-315's values in the game are based on, and which are estimates. Values follow the real radio unless a gameplay reason is given here.

## Sources

- **The model** ([ER-315 Military Radio (Game Ready)](https://sketchfab.com/3d-models/er-315-military-radio-game-ready-807a22ef39e44a80b434a69dc443f680) by Liam3D): the front panel and its markings. Everything about the controls comes from it.
- **French Army handbook TTA 150**: a likely source for French signals equipment. The copy found online is a scan without a text layer, so nothing about the ER-315 could be read from it.
- No manufacturer data sheet or manual of the ER-315 was found.

**Open:** any readable source on the ER-315 (manual, data sheet, a readable TTA 150 copy). Values marked *estimate* below should be checked against it.

## The panel (from the model)

| Control | Marking | In the game |
| --- | --- | --- |
| Mode switch F | 0, RX, PWR | Off, receive only, normal |
| Channel knob G | 0-6, HLD | Channels 0-6; HLD not used |
| Volume E | | Volume |
| Squelch D | 0, SQ, 150Hz | 150Hz as a 150 Hz tone (`CTCSS` in ACRE2); 0 and SQ the same, as ACRE2 has no noise squelch |
| Keypad | MODE 1 2 3 ☼ / AUTH 4 5 6 ALRT / SERV 7 8 9 HLC / MENU ▲ 0 → ENTR | Digits, ▲, →, MENU and ENTR work the menu; the others aren't used |
| Display | one line, about 10 characters | Channel, R / T, frequency; one menu page at a time |
| Sockets | A, B, C, F0-F2, K (24 V) | K is the battery button in the radio window |

## Values

| Value | In the game | Basis |
| --- | --- | --- |
| Band | 30-87.975 MHz | *Estimate*: the PR4G VHF band (and that of the other NATO VHF combat radios), which the panel's layout resembles |
| Channel spacing | 25 kHz on the F page, presets 500 kHz apart | *Estimate*: PR4G / NATO VHF 25 kHz raster. The 500 kHz preset spacing is a gameplay choice: M3TR Radio Suite's plan, so channel n is M3TR's channel n + 1 |
| Transmit power | 5 W carried, 50 W in the rack | *Estimate*: usual for VHF manpacks and their vehicle amplifiers |
| Range | not set directly | ACRE2 computes it from power, antenna and terrain. The aim is about 12 km with the whip over open ground, like comparable VHF manpacks; *not yet measured in the game* |
| Receiver | SINAD -117 dBm, sensitivity -117 to -50 dBm | Gameplay: M3TR Radio Suite's manpacks', so the radios behave alike |
| Battery life | 10 h, transmitting 5 times faster | *Estimate*: typical for a VHF manpack battery at a usual receive/transmit ratio |
| Mass | radio 120, battery 30 (Arma mass units) | Gameplay: in the range of ACRE2's manpacks |
| Frequency hopping, encryption, data | not modelled | ACRE2 has no simulation of them; the radio is a plain FM radio |

## Gameplay choices

- **Manpack.** The model is a closed box with a heatsink, which may be the vehicle set. It is played as a manpack with a vehicle rack, so it is useful on foot as well; the window is the same either way.
- **Headset by default**, unlike the civilian handhelds: a military radio in a net is used with a handset.
- **No CTCSS menu**: the only tone is the squelch knob's 150 Hz.
