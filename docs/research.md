# Research

What the radios' values in the game are based on, and which are estimates. Values follow the real radio unless a gameplay reason is given here.

## ER-315

### Sources

- **The model** ([ER-315 Military Radio (Game Ready)](https://sketchfab.com/3d-models/er-315-military-radio-game-ready-807a22ef39e44a80b434a69dc443f680) by Liam3D): the front panel and its markings. Everything about the controls comes from it.
- **French Army handbook TTA 150**: a likely source for French signals equipment. The copy found online is a scan without a text layer, so nothing about the ER-315 could be read from it.
- No manufacturer data sheet or manual of the ER-315 was found.

**Open:** any readable source on the ER-315 (manual, data sheet, a readable TTA 150 copy). Values marked *estimate* below should be checked against it.

### The panel (from the model)

| Control | Marking | In the game |
| --- | --- | --- |
| Mode switch F | 0, RX, PWR | Off, receive only, normal |
| Channel knob G | 0-6, HLD | Channels 0-6; HLD not used |
| Volume E | | Volume |
| Squelch D | 0, SQ, 150Hz | 150Hz as a 150 Hz tone (`CTCSS` in ACRE2); 0 and SQ the same, as ACRE2 has no noise squelch |
| Keypad | MODE 1 2 3 ☼ / AUTH 4 5 6 ALRT / SERV 7 8 9 HLC / MENU ▲ 0 → ENTR | Digits, ▲, →, MENU and ENTR work the menu; the others aren't used |
| Display | one line, about 10 characters | Channel, R / T, frequency; one menu page at a time |
| Sockets | A, B, C, F0-F2, K (24 V) | K is the battery button in the radio window |

### Values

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

### Gameplay choices

- **Manpack.** The model is a closed box with a heatsink, which may be the vehicle set. It is played as a manpack with a vehicle rack, so it is useful on foot as well; the window is the same either way.
- **Headset by default**, unlike the civilian handhelds: a military radio in a net is used with a handset.
- **No CTCSS menu**: the only tone is the squelch knob's 150 Hz.

## TRC 532-4

### Sources

- **greenradio.de**, [TRC.532](https://www.greenradio.de/htm2/e_trc.htm): four versions for different bands, 0.5 and 1.5 W, 400 frequencies with 25 kHz spacing, 7.5 V NiCd battery, 265 × 95 × 59 mm, 1.4 kg without battery, introduced in 1984 for platoon level, two PTT keys, usable with or without a handset.
- **Sellers' listings**, e.g. [radiosurplus.biz](https://radiosurplus.biz/apparati-radio/militari/ricetrasmettitore-portatile-thomson-cse-trc-532-4/): 41-50.975 MHz, and photos of the knobs.
- **The model** ([Game-Ready Military Radio](https://sketchfab.com/3d-models/game-ready-military-radio-b605b158c78b4976862e7bbccdea27eb) by Maxitaxx): the knobs and their markings, which match the photos.

**Open:** a manual or data sheet. Values marked *estimate* below should be checked against it.

### Values

| Value | In the game | Basis |
| --- | --- | --- |
| Band | 41.000-50.975 MHz in 25 kHz steps | Sellers, and the knobs: 41-50 MHz, 0-9 (100 kHz) and 00, 25, 50, 75 (kHz) give exactly the 400 frequencies. greenradio.de's "41..56" for this version doesn't fit them |
| Transmit power | 1.5 W and 0.5 W | greenradio.de; the model's power switch shows off, a small and a large flash |
| Range | not set directly | ACRE2 computes it. The arsenal's "2-4km" is ACRE2's for the SEM 52 SL; *not yet measured in the game* |
| Antenna | ACRE2's 40 cm whip of the SEM 52 | The model's whip is 40 cm long |
| Receiver | SINAD -117 dBm, sensitivity -117 to -50 dBm | *Estimate*: those of ACRE2's SEM 52 SL, a squad radio in nearly the same band |
| Battery life | 10 h, transmitting 5 times faster | *Estimate*: the same as the ER-315 |
| Mass | radio 30, battery 10 (Arma mass units) | Gameplay: 1.4 kg plus battery, more than ACRE2's handhelds, less than a manpack |
| Size | 265 mm with the battery box | greenradio.de. The model has no battery box, so its body ends 41 mm short of that; the mod's own box fills the gap |

### Gameplay choices

- **Start frequencies** (`er315_presetFrequencies[]`): 41.000 and 48.000 MHz, the ER-315's first channel in the band in `default` and `default2`. The other two presets have none in it, so they get 44.000 and 46.000 MHz, which no ER-315 channel uses.
- **Knobs stop** at their first and last figure. Whether the real ones turn all the way round isn't known.
- **Volume:** the real knob has two scales, marked with an empty and a crossed square. They probably are for squelch off and on; the game uses the larger one, as ACRE2 has no squelch noise.
- **Headset by default**, like the ER-315. The real radio has its own microphone and loudspeaker and takes a handset on the audio socket, so that socket switches between the two.
