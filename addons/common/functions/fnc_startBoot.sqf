#include "..\script_component.hpp"
/*
 * Author: Andx
 * Switches a radio on: it boots for BOOT_TIME seconds (on/off state RADIO_BOOTING, like ACRE2's
 * AN/PRC-152), during which ACRE2 neither transmits nor receives on it, then it is on. Its window
 * shows the boot screen until BOOT_SCREEN_TIME (renderGui). Run on one machine only: ACRE2 sends
 * the on/off state to the others. A radio with er315_instantOn is on straight away.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["acre_er315_id_1"] call er315_common_fnc_startBoot
 *
 * Public: No
 */

params [["_radioId", "", [""]]];

if (getNumber (([_radioId] call FUNC(getRadioConfig)) >> "er315_instantOn") == 1) exitWith {
    [_radioId, "setOnOffState", 1] call acre_sys_data_fnc_dataEvent;
};

[_radioId, "setOnOffState", RADIO_BOOTING] call acre_sys_data_fnc_dataEvent;
private _bootStart = [_radioId, "getState", "bootStart"] call acre_sys_data_fnc_dataEvent;

// getOnOffState ends the boot by itself, but ACRE2 caches the state and only picks up
// transmissions already running when it gets this event
[{
    params ["_radioId", "_bootStart"];
    if !([_radioId] call acre_sys_radio_fnc_radioExists) exitWith {};
    // Switched off meanwhile, or off and on again (that boot has its own timer)
    if (([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) != RADIO_BOOTING) exitWith {};
    if (([_radioId, "getState", "bootStart"] call acre_sys_data_fnc_dataEvent) != _bootStart) exitWith {};
    [_radioId, "setOnOffState", 1] call acre_sys_data_fnc_dataEvent;
}, [_radioId, _bootStart], BOOT_TIME] call CBA_fnc_waitAndExecute;
