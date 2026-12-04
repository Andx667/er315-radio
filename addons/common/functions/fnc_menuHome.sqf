#include "..\script_component.hpp"
/*
 * Author: Andx
 * Home page of the radio menu. Menu pages (GVAR(menuPages), page name -> function, in the order
 * of GVAR(menuOrder)) take an event: "render" returns the LCD fields (field name -> value, see
 * RscRadioDialog.hpp), "key" gets a key's action and digit (see menuKey) and returns whether the
 * page used it; menuKey handles the rest. The home page uses the home layout of the LCD, the other
 * pages the menu layout (title and line1: the display has one line).
 *
 * Arguments:
 * 0: Event, "render" or "key" <STRING>
 * 1: Action, for "key" <STRING>
 * 2: Digit, for "key" <STRING>
 *
 * Return Value:
 * LCD fields for "render" <HASHMAP>, whether the key was used for "key" <BOOL>
 *
 * Example:
 * ["render"] call er315_common_fnc_menuHome
 *
 * Public: No
 */

params [["_event", "", [""]], ["_action", "", [""]], ["_digit", "", [""]]];

private _radioId = GVAR(currentRadioId);

// Up and down step through the channels like the channel knob
if (_event == "key") exitWith {
    if !(_action in ["up", "down"]) exitWith {false};
    ["channel", parseNumber (_action == "down")] call FUNC(onKnob);
    true
};

private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
private _channelData = [_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent;
private _receiving = [_radioId, "receiving", false] call acre_sys_data_fnc_getScratchData;
private _transmitting = [_radioId, "PTTDown", false] call acre_sys_data_fnc_getScratchData;

createHashMapFromArray [
    ["channel", str _channel],
    // T while transmitting, R while receiving
    ["rxtx", ["", "R", "T"] select ([parseNumber _receiving, 2] select _transmitting)],
    ["frequency", (_channelData getVariable ["frequencyRX", 0]) toFixed 3]
]
