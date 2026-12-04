#include "..\script_component.hpp"
/*
 * Author: Andx
 * BAT status page of the radio menu: the battery's charge, with EXT while a vehicle rack powers
 * the radio and charges it. See menuHome for the events.
 *
 * Arguments:
 * 0: Event, "render" or "key" <STRING>
 *
 * Return Value:
 * LCD fields for "render" <HASHMAP>, false for "key" (uses no keys) <BOOL>
 *
 * Example:
 * ["render"] call er315_common_fnc_menuBattery
 *
 * Public: No
 */

params [["_event", "", [""]]];

if (_event == "key") exitWith {false};

private _radioId = GVAR(currentRadioId);
private _charge = [_radioId, "getState", "batteryCharge"] call acre_sys_data_fnc_dataEvent;
private _rackPower = [_radioId, "getState", "rackPower"] call acre_sys_data_fnc_dataEvent;

createHashMapFromArray [
    ["title", "BAT"],
    ["line1", switch (true) do {
        case (!GVAR(batteries)): {"---"};
        case (_charge < 0): {"NONE"};
        // In a vehicle rack: vehicle power, charging
        case (!isNil "_rackPower" && {_rackPower > 0}): {format ["%1%2 EXT", round (_charge * 100), "%"]};
        default {format ["%1%2", round (_charge * 100), "%"]};
    }]
]
