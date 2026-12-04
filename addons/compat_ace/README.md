# er315_compat_ace

ACE3 support: swapping radio batteries through the ACE3 interaction menu. The battery logic itself (charge, drain, settings, empty radios switching off) is in `er315_common`; this addon is the player side. Copied from M3TR Radio Suite's `m3trs_batteries`.

It needs ACE3 and is loaded only when ACE3 is (`skipWhenMissingDependencies`). Without ACE3, batteries still drain if enabled and are swapped only in the radio windows (`er315_common_fnc_onBattery`).

## How it works

- An object action on the player at `["ACE_SelfActions", "ACRE_Interact", <radio ID>]` for each carried ER315 radio (`er315_common_fnc_getCarriedRadios`), added on CBA's `loadout` and `unit` player events, never removed, and hidden while the radio isn't carried.
- Only while batteries are enabled (`er315_common_batteries`): the player events are added after `CBA_settingsInitialized`, and the setting needs a mission restart to change.
- A modifier function shows the charge in the entry's name.
- `fnc_batteryActions`: *Remove battery* for the battery in the radio, and *Insert* / *Swap to* for each charge level of the radio's own battery (`er315_battery`) the player carries. The work is done by `er315_common_fnc_removeBattery` and `er315_common_fnc_insertBattery`, run through `er315_common_fnc_changeBattery` (which animates the swap for radios whose battery shows in their window; neither ER315 radio's does, so it changes it straight away). The ACE3 entries are the way to pick a battery with a given charge; a click in the window always puts in the fullest.
