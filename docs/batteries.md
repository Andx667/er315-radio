# Batteries

Each radio comes with a full battery. With batteries enabled, the battery drains while the radio is switched on, and an empty radio switches off until its battery is swapped.

!!! info "Requirements"
    Batteries are off by default: enable them in the CBA settings. Batteries can be swapped in the radio window, or through the [ACE3](https://github.com/acemod/ACE3) interaction menu, which also lets you pick which battery.

| Battery | Classname | Fits | Battery life (default) |
|---|---|---|---|
| ER-315 Battery | `er315_radio_battery` | ER-315 | 10 hours |
| TRC 532-4 Battery | `er315_trc532_battery` | TRC 532-4 | 10 hours |

## Settings

*Options > Addon Options > ER-315 Radio > Batteries*:

| Setting | Default | What it does |
|---|---|---|
| Batteries | off | Turns batteries on. Changing it needs a mission restart. |
| ER-315 battery life (hours) | 10 | How long a full battery lasts in a radio that is switched on and only receiving. |
| TRC 532-4 battery life (hours) | 10 | The same for the TRC 532-4. |
| Charge time in a vehicle rack (hours) | 2 | How long a [vehicle rack](er315.md#vehicle-rack) takes to charge an empty battery. 0: racks don't charge. |

The defaults are estimates, see [Research](research.md). Most missions are shorter: lower the battery life to make batteries matter.

!!! note "Accelerated time of day"
    Battery life counts mission time, not the time of day. If the mission speeds up the day (`setTimeMultiplier`, e.g. the server's time acceleration), a battery still lasts the set hours of real time. With ×10 acceleration, a 10-hour battery lasts 100 in-game hours. To get a battery life in in-game hours, divide by the multiplier: 1 hour for 10 in-game hours at ×10. `skipTime` doesn't drain batteries either.

## How batteries drain

- A battery drains while its radio is switched on.
- Transmitting drains it 5 times as fast as receiving.
- A radio that is switched off doesn't drain.
- A radio in a vehicle rack runs on vehicle power: it doesn't drain, and the rack charges its battery, switched on or off.

The ER-315 shows the charge on its BAT menu page (EXT in a vehicle rack), the TRC 532-4 in the tooltip of its battery. When a battery runs empty, the radio switches off and you get a notification. It stays off until it gets a battery with charge left.

A radio left switched on boots again after its battery is put in or swapped, or when it is mounted in a vehicle rack. The ER-315 can send and receive after 3 seconds; its start screen lasts about 8 seconds. The TRC 532-4 works straight away.

## Swapping

### In the radio window

**ER-315:** the battery box is under the radio, so the window doesn't show it. Click the 24 V socket K, lower right on the panel, to put in the fullest battery you carry; a battery already in the radio goes back to your inventory. This also works while the radio is off with an empty battery. The tooltip shows what a click does.

**TRC 532-4:** click the battery at the bottom of the radio to take it out, and click there again to put in the fullest battery you carry.

### With ACE3

Open ACE3 self interaction (default <kbd>Ctrl</kbd>+<kbd>Win</kbd>) > *Radios* (ACRE2's radio menu) > your radio > *Battery: ...*. It shows the charge, and inside:

- *Remove battery* takes the battery out and puts it in your inventory (on the ground if you have no room). Without a battery the radio is off.
- *Insert battery* / *Swap to battery* puts in a battery you carry, one entry per charge level, fullest first. A battery already in the radio goes back to your inventory with its charge.

## Spare batteries

A battery is a magazine: its round count is its charge in percent, and it keeps its charge when it is taken out, handed over or put in a crate. The inventory shows it like a partly used magazine.

```sqf
player addMagazine "er315_radio_battery";           // full
player addMagazine ["er315_radio_battery", 50];     // half charged
_crate addMagazineCargoGlobal ["er315_radio_battery", 4];
```

A spare battery keeps the charge it has; only a battery in a radio in a vehicle rack charges.
