# er315_common

The ACRE2 radio implementation of the ER-315 and its vehicle rack, and of the TRC 532-4. The radio addons only add their config, models and radio window pictures. Copied from M3TR Radio Suite's `m3trs_common` (by way of Civilian Radio Suite) and cut down: no radio station, swappable or ground spike antennas, GPS, CTCSS menu or replaced items. Kept from M3TR: the receive-only mode, vehicle racks with rack power and battery charging. Added: the squelch knob, and radios without channels.

## How it works

### Adding a radio

1. Item (`CfgWeapons`): a class inheriting `ACRE_BaseRadio`, plus `ER315_RADIO_IDS(<class>)` from `main/script_radio_ids.hpp` for the 512 unique ID classes ACRE2 swaps in when a radio is handed out. ACRE2 builds the ID names with `format ["%1_id_%2", ...]`, so that naming is fixed.
2. The classname has to start with `ACRE` (we use `ACRE_ER315`, and `ACRE_ER315_RACK` for the rack): ACRE2 ignores every other inventory item when looking for radios (`acre_sys_core_fnc_getGear`, `acre_sys_server_fnc_masterIdTracker`). A radio without the prefix never gets an ID, and nothing errors.
3. ACRE2 component (`CfgAcreComponents`): a class of the same name inheriting `er315_common_radioBase`, which wires every interface to the functions here. The radio sets `name`, `isPackRadio`, receiver (`sinadRating`, `sensitivityMin/Max`), `connectors[]`, `defaultComponents[]` and:
   - `er315_dialog`: its dialog class
   - `er315_transmitPower`: transmit power in mW for its presets
   - `er315_lowTransmitPower`, `er315_presetFrequencies[]`, `er315_frequencyMin/Max`, `er315_instantOn`: see *Radios without channels*
   - `er315_volumeIsPower`: 1 if volume all the way down switches the radio off (radios without a power switch)
   - `er315_knobImages`: format string for its knob pictures (`%1` knob, `%2` position), usually `QPATHTOF(data\ui\knobs\%1_%2_ca.paa)`
   - `er315_battery`, `er315_batteryLife`, `er315_batteryTransmitFactor`: its battery, see *Batteries*
4. Dialog: inherits `er315_common_RadioDialog`, with a picture, LCD controls (`er315_common_LcdText`, `LcdSegment`, `LcdBar`, placed with `LCD_POS`), `er315_common_Knob` controls and the key area (`er315_common_KeyArea`, `KeyPressed`, `er315_keys[] = GUI_KEYS`), all placed from the radio's generated `gui_layout.hpp`. All radio dialogs share the IDD and IDCs in `script_radio.hpp` (`IDC_CHANNEL`, `IDC_VOLUME`, `IDC_POWER`, `IDC_SQUELCH`, ...); a radio only adds the controls it has.

`XEH_preInit` registers the presets of every `CfgAcreComponents` class with `er315_isRadio = 1` and adds its battery life setting, so radio addons need no scripts.

### Radio data and presets

- ACRE2 calls the interface functions with `[radioId, event, eventData, radioData]` and syncs `radioData` between machines itself; the functions only read and write that hash.
- Radio data: `channels` (array of channel hashes copied from the preset), `currentChannel` (0-6, the channel knob's position), `volume` (knob position 0-1; `getVolume` returns its cube as the gain), `radioOn` (0 off, 0.5 booting, 1 on), `bootStart` (see *Booting*), `speaker` (false: headset, the default; AUD page), `rxOnly` (mode switch on RX), `squelchKnob` (0, SQ, 150Hz), `switchPower` (transmit power in mW of the power switch's low position, else 0), `rackPower` (transmit power from the rack, 0 when not racked) and ACRE2's own `ACRE_INTERNAL_RADIOSPATIALIZATION`, which ACRE2 reads by name.
- Presets (`fnc_registerPresets`): one channel plan (`script_component.hpp`), see *Channels*. Each channel hash holds every key ACRE2's signal code reads (`mode`, `frequencyTX/RX`, `power`, `modulation`, `encryption`, `TEK`, `trafficRate`, `syncLength`, `CTCSSTx/Rx`, `squelch`), so `getChannelData` returns the stored hash without copying. They also hold empty `label`, `name` and `description` for channel names: `acre_api_fnc_setPresetChannelField` only sets keys a channel already has and maps between these names only for ACRE2's own radios, so missions may use any of the three. `getChannelDescription` (ACRE2's `getListInfo` too) shows the first one set, else "Channel n". The CH page shows its first `CHANNEL_NAME_LENGTH` characters next to the channel number.
- `setChannelData` is a no-op: programming a radio in play isn't supported yet. Presets can be changed with ACRE2's `acre_api_fnc_setPresetChannelField` before radios are created, because `initializeRadio` copies the channels from the preset and the channel keys are ACRE2's standard field names.
- `fnc_getRadioConfig` maps a radio or rack ID (CfgWeapons, or CfgVehicles for a rack) to its `CfgAcreComponents` class and caches it, because reception reads the receiver sensitivity many times a second.

### Channels

- Each preset has 7 channels (`CHANNEL_COUNT`), 0-6 like the real radio's channel knob G. Channel n of preset `default` is on 40.000 + n × 0.5 MHz; each further preset starts 8 MHz higher (`PRESET_BASE_FREQUENCY`, `PRESET_SPACING`, `CHANNEL_SPACING`), so missions can give each side its own (default 40.0-43.0, default2 48.0-51.0, ...). That is M3TR Radio Suite's VHF plan, so ER-315 channel n is M3TR channel n + 1 of the same preset. No tone.
- The channel knob and ▲ on the home page step through 0-6 (`fnc_onKnob`); CH takes one digit 0-6; F accepts frequencies in the radio's band, 30.000-87.975 MHz (`MIN_FREQUENCY`, `MAX_FREQUENCY`).

### Radios without channels

The TRC 532-4 is tuned with three knobs and has no display or menu:

- `er315_presetFrequencies[]` (MHz, one per preset) replaces the channel plan: `registerPresets` gives each preset one channel on that frequency. `getChannelDescription` then returns the frequency, so ACRE2's radio list shows it.
- `onKnob` `mhz`, `khz100` and `khz` change the current frequency by 1 MHz, 100 kHz and 25 kHz, within `er315_frequencyMin` and `er315_frequencyMax`, and store it like the F page (`fnc_setFrequency`). They work in whole 25 kHz steps and divide once: that gives the same number as typing the frequency, which ACRE2 compares exactly. A knob stops at its ends instead of carrying over.
- `er315_lowTransmitPower` (mW) makes the middle position of the power switch low power instead of RX: radio state `switchPower`, used by `applyChannelSettings` unless a rack gives the power.
- `er315_instantOn = 1` skips the boot below.
- `onKnob` `audio` switches the `speaker` state, which the ER-315 does on its AUD page.

### Booting

Switching a radio on boots it with the same timing as ACRE2's AN/PRC-152: it works after 3 s (`BOOT_TIME`, logo on the LCD), and its boot screen ends after 8.25 s (`BOOT_SCREEN_TIME`, progress bar for the last 5.25 s). `fnc_startBoot` sets the on/off state to 0.5 (`RADIO_BOOTING`) and, after `BOOT_TIME`, to 1. ACRE2 only transmits and receives on radios whose state is exactly 1.

- **What boots:** switching on with a knob (`onKnob`), and a switched-on radio getting power: a battery put in or swapped (`insertBattery`, batteries enabled), or a radio without charge mounted in a rack (`rackMountRadio`, only on the machine that mounts it, as ACRE2 runs that event everywhere). New radios start on, and `setOnOffState` 1 from outside switches on at once.
- **The final event** is needed although the time is known: on `setOnOffState` ACRE2 clears its cached on/off states and picks up transmissions already running. The timer only sends it if the radio is still in the boot it belongs to (same `bootStart`).
- **No stuck radios:** each machine stores `bootStart` (`CBA_missionTime`) when the state becomes 0.5, and `getOnOffState` returns 1 once `BOOT_TIME` has passed, even if the player who switched it on disconnected. `radioOn` then stays 0.5, so check `radioOn` with `> 0`, and use `getOnOffState` to ask whether the radio is ready.
- **Display:** until `BOOT_SCREEN_TIME` after `bootStart`, `renderGui` sets `GVAR(bootScreen)`, shows the `logo` layout (until `BOOT_TIME`) or the `boot` layout with the fields `name` and `progress`, and resets the menu to the home page. `onKey` ignores the keys meanwhile; the knobs work. This is display only: during the progress bar the radio already sends and receives.

### Reception

`fnc_handleMultipleTransmissions`: the strongest compatible transmission wins (same modulation, same encryption and key, matching CTCSS tone if set, see *Squelch*). With ACRE2's interference setting on, it keeps `best / (best + others)` of its strength. Anything below the radio's `sensitivityMin` (plus the channel squelch) is dropped. `fnc_setReceiving` plays the squelch clicks when reception starts or stops.

### Radio window

`fnc_openGui` opens the radio's `er315_dialog`; `fnc_renderGui` fills the LCD, turns the knobs and sets the tooltips; `fnc_onKnob` handles `channel`, `volume`, `power`, `squelch` and the TRC 532-4's clicks (left click up, right click down). `power` is the mode switch F, 0, RX and PWR: RX is the radio on with radio state `rxOnly` (synced, so it stays with the radio and in racks), and `fnc_handlePTTDown` refuses PTT with `Acre_GenericBeepLow` while it is set. Switching on from 0 passes RX first, like the real switch. While the window is open, a PFH runs `renderGui` every 0.25 s (`LCD_REFRESH_INTERVAL`), so reception, transmission and battery show live; it removes itself when the window closes.

**LCD.** The build takes the fixed reading baked into the texture off the window picture, and the dialog draws its own in Arma's `LCD14` (14-segment) font, on one line like the original's: channel, R / T, frequency. Controls with `er315_lcd = 1` are hidden while the radio is off. A control with an `er315_field` shows that field of the current menu page: text controls through `er315_format`, bars (`LcdBar`) as 0-1, segments (`er315_segment = n`) while the value is at least n. Controls without a field are the radio's fixed markings (`CH`, `BAT`, ...). `renderGui` collects the LCD controls once per window.

**Keys and menu.** One invisible button (`IDC_KEYS`) covers the keypad (`GUI_KEYPAD`, around all keys); it must not overlap a knob, or it takes the knob's clicks. `fnc_onKey` finds the key under the mouse in the dialog's `er315_keys[]` (`{name, x, y, w, h}`, fractions of the keypad region, generated by the build from the key objects), darkens it briefly (`IDC_KEY_PRESSED`) and clicks. While the radio is on, it looks the key up in the dialog's `er315_keyActions[]` (`{key, action, digit}`) and passes action and digit to `fnc_menuKey`. The ER-315: digits type; ▲ is `up` (on the home page the next channel, on the menu pages the previous page), → `next`, MENU `clear`, ENTR `enter`. MODE, AUTH, SERV, ALRT, HLC and the light key do nothing.

`fnc_menuKey` gives the key to the current page first (`GVAR(menuPage)`, a function in `GVAR(menuPages)`); a page returns whether it used it. Otherwise `next` / `down`, `prev` / `up`, `home` and `last` move through `GVAR(menuOrder)` and `clear` goes home. A page takes `["render"]` and returns the LCD fields as a hashmap, or `["key", action, digit]`. The home page uses the LCD's home layout; all other pages share the menu layout (`er315_page = "menu"` controls: `title`, `line1`). `GVAR(menuInput)` holds typed digits (cleared on page change and when the window opens), `GVAR(menuMessage)` a one-off message shown on `line1` until the next key. The LCD texts are the radio's own wording, not translated.

| Page | Function | Keys |
|---|---|---|
| (home) | `fnc_menuHome` | `up` / `down`: channel; shows channel, R / T and frequency |
| CH | `fnc_menuChannel` | one digit (0-6), `enter` switches channel, `clear` deletes it; shows the channel name if a mission set one |
| F | `fnc_menuFrequency` | five digits (`##.###` MHz), `enter` sets the current channel's frequency, `clear` deletes a digit |
| AUD | `fnc_menuAudio` | `enter` switches between headset and loudspeaker: synced radio state `speaker`, read by `fnc_isExternalAudio` |
| BAT | `fnc_menuBattery` | none: charge, `EXT` in a rack |
| LNK | `fnc_menuLink` | none: transmit power and received or last signal in dBm (`handleMultipleTransmissions` keeps it as scratch `signal`) |

**Frequencies.** F only accepts frequencies in the radio's band. Channel hashes can't be sent over the network, so a change is the radio state `frequencies` (`[channel index, MHz]`), set with `setState`, so every machine and JIP get it. `fnc_applyChannelSettings` gives the channel a local copy with that frequency (TX and RX), the squelch tone and the rack's power, cached per channel in scratch data. The cache must be an array (or ACRE2 hash): ACRE2's garbage collector deletes every ACRE2 hash it can't reach through arrays and hashes. ACRE2's `setChannelData` stays unsupported.

**Squelch.** The squelch knob D (radio state `squelchKnob`) has 0, SQ and 150Hz. 0 and SQ behave the same here (ACRE2 has no noise to open on); 150Hz sends and requires a 150 Hz tone (`SQUELCH_TONE`, as `CTCSSTx` / `CTCSSRx` through `applyChannelSettings`), so two ER-315 on 150Hz only hear each other and not radios without it.

Knobs turn by swapping pictures: each knob has a picture control (`IDC_CHANNEL_PICTURE`, `IDC_VOLUME_PICTURE`, `IDC_POWER_PICTURE`, `IDC_SQUELCH_PICTURE`) under its invisible button, and `renderGui` shows the frame for the current state: the channel, `round (volume / 0.2)`, the mode switch and the squelch knob. The frames come from the `gui` step of `tools/build_models.py`, which also fixes the positions' angles. `renderGui` runs on every change from the window and on the LCD refresh, so changes made elsewhere (keybinds, API) show too.

**Battery animation** (from M3TR, for a battery that shows in the window like ACRE2's AN/PRC-343 handle: the TRC 532-4; the ER-315 doesn't use it, its battery box is under the radio). The window picture is rendered without the battery; a picture control (`IDC_BATTERY_PICTURE`) shows it, and `renderGui` hides it while no battery is in. `fnc_changeBattery`, called by the batteries addon's ACE3 actions and by the battery button, opens the window and flips that picture through `er315_batteryFrames` frames (`battery_<n>` in the knob pictures) with a PFH: the battery slides down and fades out (fading uncovers the picture without battery), the code that changes the battery runs, and if a battery is in afterwards it slides back on (`BATTERY_SLIDE_TIME`, `BATTERY_SWAP_PAUSE`). `GVAR(batteryAnimating)` keeps `renderGui` off the picture meanwhile. If the window closes early, the battery is still changed. Radios whose dialog has no frames (the ER-315) change it straight away.

A battery button (`IDC_BATTERY`) calls `fnc_onBattery`; the dialog's `er315_batteryButton` says what it does. `"slot"` (the TRC 532-4, for a battery that shows: an invisible button on `GUI_BATTERY_VISIBLE`, from a mask render): left click takes the battery out, or without one puts in the fullest the player carries. `"swap"` (the ER-315: a button on the 24 V socket K, as the window doesn't show the battery): always puts in the fullest, swapping the one in it, and clicks. It works while the radio is off, unlike the keys, so a dead radio can get a new battery. Like the ACE3 entries, only with batteries enabled and for carried radios, not racked ones; `renderGui` hides the button otherwise and sets its tooltip.


### Vehicle racks

- The rack `ACRE_ER315_RACK` is a `CfgAcreComponents` class inheriting `er315_common_rackBase` plus a `CfgVehicles` class of the same name (base `ACRE_BaseRack`) with `ER315_RADIO_IDS`. It sets `connectors[]` (`{"Antenna", ...}`, `{"Radio", CONNECTOR_ER315_RACK}` at index 1), a default antenna and a `er315_radios` class with one class per radio it takes (named after the radio) holding its `transmitPower` in the rack.
- The radio has a `{"Vehicle", CONNECTOR_ER315_RACK}` connector at index 2. `CONNECTOR_ER315_RACK` (102; M3TR Radio Suite 100, Russian Radio Suite 101, ER-315 Radio 102, Western Radio Suite 103: each mod has its own) is our own type: ACRE2 only connects equal types, so our radio and other racks never mix.
- State, initialisation and antenna handling are ACRE2's rack functions, wired in `er315_common_rackBase` like ACRE2's VRC racks. ACRE2 attaches a rack's antennas only from the vehicle's `AcreRacks` entry (`defaultComponents[]`) or `acre_api_fnc_addRackToVehicle`'s components, never from the rack's own `CfgAcreComponents` class, so `fnc_rackInitialize` hands ACRE2's `initializeRack` the rack's own `defaultComponents[]` (the vehicle antenna) when the entry gives none. ACRE2 looks for a mounted radio's antennas through the rack (`acre_sys_components_fnc_findAntenna`) and takes the best signal of all of them, so the radio's own whip counts too. `fnc_rackMountableRadio`, `fnc_rackMountRadio` and `fnc_rackUnmountRadio` are ours: mounting connects the rack's radio connector to the radio (so it transmits through the rack's antenna) and sets the radio's synced `rackPower` state (50 W, the real vehicle amplifier's); unmounting clears it. ACRE2 runs both events on every machine, but the radio states are synced, so only the machine where it happened stores the battery charge and sets `rackPower`.
- No rack is added to any vehicle by default; vehicle configs (`AcreRacks`) and missions (`acre_api_fnc_addRackToVehicle`) add them. ACRE2's rack interaction needs ACE3's interaction menu; that's ACRE2's requirement, our code doesn't use ACE.

### ACRE2 internals used

ACRE2 has no public API for implementing radios; its own guide ("Creating New Radio") builds radios on these functions, all marked `Public: No`. This is a deliberate exception to the "public functions only" rule. Check them when updating ACRE2:

- `acre_sys_data_fnc_dataEvent`, `guiDataEvent`, `guiInteractEvent`, `getPresetData`, `registerRadioPreset`, `getScratchData`, `setScratchData`
- `acre_sys_radio_fnc_canOpenRadio`, `radioExists`, `setRadioOpenState`, `canUnitTransmit`, `canUnitReceive`, `playRadioSound`, `getRadioObject`
- Racks: `acre_sys_rack_fnc_getMountedRadio`, and in config `getState`, `setState`, `initializeRack`, `attachComponent`; `acre_sys_components_fnc_attachComplexComponent`
- `acre_sys_sounds_fnc_loadSound`, `playSound`; `acre_main_fnc_fastHashCreate`, `fastHashCopy`
- Settings `acre_sys_core_defaultRadioVolume`, `fullDuplex`, `interference`

The code is our own implementation of that interface. ACRE2 and this mod are both GPL-3.0; code adapted from ACRE2 keeps its original author in the function header.

One CBA internal is used the same way: `fnc_openGui` calls `CBA_events_fnc_initDisplayCurator` on the radio window so CBA keybinds (PTT) keep working while it is open. CBA has no public function for that; ACRE2's radios and ACE3's progress bar call the same one. Check it when updating CBA.

### Batteries

- **Settings:** batteries are opt-in.
  - `er315_common_batteries` turns them on. It's global and needs a mission restart.
  - Each radio gets its own battery life setting, `er315_common_batteryLife_<radio class>`, in hours. They're added in `initSettings.inc.sqf`, with the radio's `er315_batteryLife` as the default.
  - `er315_common_rackChargeTime`: hours a vehicle rack takes to charge an empty battery (default 2, 0 off).
- **Radio config:** `er315_battery` (its battery item), `er315_batteryLife` (hours) and `er315_batteryTransmitFactor` (how many times faster transmitting drains).
- **Battery items:** a battery item is a magazine (`CfgMagazines`, `count = 100`) whose round count is its charge in percent. So each battery keeps its own charge in inventories and containers, and Arma syncs it.
- **Charge, without ticking:**
  - Radio data `battery` holds `[item, charge 0-1, CBA_missionTime]`, with the item `""` when the battery is taken out. The charge is the one at that time.
  - `fnc_getBatteryCharge` works out the current charge. A radio that is on, not in a rack (`rackPower`) and has a battery drains `1 / life` per second. A racked radio charges `1 / (3600 * er315_common_rackChargeTime)` per second up to full, on or off (0: no charging). Mounting and unmounting already store the charge up to then (`fnc_updateBattery`), so the switch between draining and charging needs nothing else.
  - `getState "batteryCharge"` returns that charge (-1 without a battery), so other code doesn't need the radio data.
- **Keeping machines in step:** ACRE2 replays data events on every machine, so the battery state is one value computed on the machine that changes it, sent with `setStateCritical`: ACRE2 holds plain `setState` changes back for up to 5 s, and other machines would mute a radio that just got a battery (ACRE2's receivers check the sender's radio with their own copy of its data) or miss a rack's power if the player who mounted it left meanwhile.
  - `fnc_updateBattery` stores the charge up to now before anything that changes how the battery drains.
  - It also runs after PTT up, where it subtracts the transmission's extra drain: `er315_batteryTransmitFactor - 1` times its length. `handlePTTUp` sends that drain with the CBA event `er315_common_transmitDrain` to the machine of the radio's holder (`acre_sys_radio_fnc_getRadioObject`), which stores it: on a radio used by someone else (ACRE2's external use) the transmitting machine's copy may not yet have the holder's last battery change, and writing the whole battery state from it would undo that change.
  - `setOnOffState` is itself an event that runs on every machine, so it updates the radio data directly.
- **Empty radios:** `getOnOffState` reports a switched-on radio as off while its charge is 0 or it has no battery, except in a rack (vehicle power). A radio class without `er315_battery` gets no `battery` state and no battery life setting, and ignores batteries. The power switch stays where the player put it: `onKnob` toggles it from the radio state `radioOn`, not `getOnOffState`, so an empty radio can still be switched off. The window's battery button works for radios carried by `acre_player`, the unit whose window is open, also under Zeus remote control.
  - So an empty radio goes off on every machine at the same time, without any network message.
  - Switching it on again does nothing until it gets a battery with charge left.
- **Notification:** `fnc_checkBatteries` runs every 10 s on clients while batteries are enabled. It notifies the player once when one of their radios (`acre_api_fnc_getCurrentRadioList`) runs empty while switched on.
- **Swapping:** `fnc_insertBattery` and `fnc_removeBattery` swap the radio's battery with one from the unit's inventory.
  - The ACE3 swap actions live in `er315_compat_ace`.
  - To remove a magazine with a given round count, they use `addMagazineAmmoCargo` with -1 on the container that holds it.

## Known limits

- No channel programming on a radio in play; channels come from the preset.
- No frequency hopping, encryption or the real radio's other modes (MODE, AUTH, ALRT, ...).
- Transmit drain is counted at PTT up, so a nearly empty radio finishes its transmission and switches off afterwards.
