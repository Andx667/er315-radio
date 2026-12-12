# ER-315 Radio

<p align="center">
    <img src="./img/banner.jpg" alt="ER-315 Radio">
</p>

<p align="center">
    <a href="https://github.com/Andx667/er315-radio/issues">
        <img src="https://img.shields.io/github/issues-raw/Andx667/er315-radio.svg?style=flat-square&label=Issues" alt="ER-315 Radio Issues">
    </a>
    <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3850849925">
        <img src="https://img.shields.io/steam/downloads/3850849925.svg?style=flat-square&label=Downloads" alt="ER-315 Radio Downloads">
    </a>
    <a href="https://github.com/Andx667/er315-radio/blob/main/LICENSE">
        <img src="https://img.shields.io/badge/License-GPL--3.0-blue?style=flat-square" alt="ER-315 Radio License">
    </a>
    <br>
    <img src="https://img.shields.io/github/actions/workflow/status/Andx667/er315-radio/check.yml?style=flat-square&label=Check" alt="Check">
    <img src="https://img.shields.io/github/actions/workflow/status/Andx667/er315-radio/validate.yml?style=flat-square&label=Validate" alt="Validate">
</p>

__Requires__ [CBA_A3](https://github.com/CBATeam/CBA_A3) and [ACRE2](https://github.com/IDI-Systems/acre2). [ACE3](https://github.com/acemod/ACE3) is optional: it adds swapping batteries through the interaction menu (ACRE2's vehicle rack interaction needs it too).

__ER-315 Radio__ (ER315) adds two French military VHF radios to ACRE2: the ER-315 as a manpack, with a radio window and menus like M3TR Radio Suite's and a vehicle rack, and the TRC 532-4 handheld.

The project is entirely __open-source__ and any contributions are welcome.

Radio Matrix: <https://radio.andx.eu>  
Documentation: <https://andx667.github.io/er315-radio/>  
Steam Workshop: <https://steamcommunity.com/sharedfiles/filedetails/?id=3850849925>  
Discord: <https://discord.gg/ag4v6kxYAa>  

## Features

- The ER-315 as an ACRE2 manpack radio, 30-87.975 MHz, with a radio window like the real radio's front panel: turning knobs, clickable keys and a working display
- Mode switch with receive-only, and a squelch knob whose 150 Hz position keeps a net to itself
- Radio menus: channel select, frequency per channel, headset or loudspeaker, battery and link status
- Vehicle rack: 50 W through the vehicle antenna, on vehicle power, charging the radio's battery. Added to vehicles by their config or the mission
- The TRC 532-4 as an ACRE2 handheld, 41-50.975 MHz with 0.5 or 1.5 W, tuned with the three frequency knobs on its top like the real radio
- Optional batteries that drain while the radio is on, swapped in the radio window or with ACE3
- Inventory items and a placeable item for Eden and Zeus

Report bugs and ideas in the [issues](https://github.com/Andx667/er315-radio/issues).

## Contributing

For new contributors, see the [Contributing Setup & Guidelines](./.github/CONTRIBUTING.md). The models are built from the Blender sources in `assets/` with `tools/build_models.py`, the promo images with `tools/promo/build_promo.py`, the labelled pictures in the docs with `tools/build_docs_pictures.py` (see [assets/README.md](./assets/README.md)).

## Credits

- ER-315: [ER-315 Military Radio (Game Ready)](https://sketchfab.com/3d-models/er-315-military-radio-game-ready-807a22ef39e44a80b434a69dc443f680) by Liam3D, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); modified: scaled, split into parts, knobs separated
- TRC 532-4: [Game-Ready Military Radio](https://sketchfab.com/3d-models/game-ready-military-radio-b605b158c78b4976862e7bbccdea27eb) by Maxitaxx, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); modified: scaled, split into parts, knobs separated, a battery box made from part of the housing added
- The radio code is based on [M3TR Radio Suite](https://github.com/Andx667/m3tr-radio-suite), the model pipeline on [Russian Radio Suite](https://github.com/Andx667/russian-radio-suite), by way of [Civilian Radio Suite](https://github.com/Andx667/civilian-radio-suite)

## License

ER-315 Radio is licensed under the [GNU General Public License v3.0](./LICENSE), like ACRE2. The models and textures are based on assets licensed CC BY 4.0, see [Credits](#credits).
