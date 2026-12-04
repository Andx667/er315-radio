#include "..\script_component.hpp"
/*
 * Author: Andx
 * LINK status page of the radio menu: the power the radio transmits with and the strength of the
 * signal it receives, or of the last one it heard (handleMultipleTransmissions keeps it), in dBm.
 * See menuHome for the events.
 *
 * Arguments:
 * 0: Event, "render" or "key" <STRING>
 *
 * Return Value:
 * LCD fields for "render" <HASHMAP>, false for "key" (uses no keys) <BOOL>
 *
 * Example:
 * ["render"] call er315_common_fnc_menuLink
 *
 * Public: No
 */

params [["_event", "", [""]]];

if (_event == "key") exitWith {false};

private _radioId = GVAR(currentRadioId);
private _power = ([_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent) getVariable ["power", 0];
private _signal = [_radioId, "signal"] call acre_sys_data_fnc_getScratchData;

createHashMapFromArray [
    ["title", "LNK"],
    // Transmit power, then the received or last signal in dBm
    ["line1", format ["%1W %2", round (_power / 1000), [round _signal, "---"] select (isNil "_signal")]]
]
