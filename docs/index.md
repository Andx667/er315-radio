# ER-315 Radio

**ER-315 Radio** (ER315) adds two French military VHF radios to ACRE2: the [ER-315](er315.md) as a manpack, with a radio window and menus like M3TR Radio Suite's and a [vehicle rack](er315.md#vehicle-rack), and the [TRC 532-4](trc532.md) handheld.

The project is entirely open-source and any contributions are welcome.

!!! info "Requirements"
    ER-315 Radio requires [CBA_A3](https://github.com/CBATeam/CBA_A3/releases/latest) and [ACRE2](https://github.com/IDI-Systems/acre2/releases/latest). [ACE3](https://github.com/acemod/ACE3) is optional: it adds swapping batteries through the interaction menu, and ACRE2's vehicle rack interaction needs it.

## Features

- The ER-315 as an ACRE2 manpack radio, 30-87.975 MHz, with a radio window like the real radio's front panel: turning knobs, clickable keys and a working display
- Mode switch with receive-only, and a squelch knob whose 150 Hz position keeps a net to itself
- Radio menus: channel select, frequency per channel, headset or loudspeaker, battery and link status
- Vehicle rack: 50 W through the vehicle antenna, on vehicle power, charging the radio's battery. Added to vehicles by their config or the mission
- The [TRC 532-4](trc532.md) as an ACRE2 handheld, 41-50.975 MHz with 0.5 or 1.5 W, tuned with the three frequency knobs on its top like the real radio
- Optional [batteries](batteries.md) that drain while the radio is on, swapped in the radio window or with ACE3
- Inventory items and a placeable item for Eden and Zeus
