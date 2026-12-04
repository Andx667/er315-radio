#include "..\script_component.hpp"
/*
 * Author: Andx
 * CHAN page of the radio menu: the channel and its name; type a channel number (0-6) and confirm
 * with ENTR (enter) to change to it. Clear deletes the digit, and with nothing typed goes back
 * home. See menuHome for the events.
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
 * ["render"] call er315_common_fnc_menuChannel
 *
 * Public: No
 */

params [["_event", "", [""]], ["_action", "", [""]], ["_digit", "", [""]]];

private _radioId = GVAR(currentRadioId);
private _current = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;

if (_event == "key") exitWith {
    if (_digit != "") exitWith {
        GVAR(menuInput) = _digit;
        true
    };
    switch (_action) do {
        case "clear": {
            if (GVAR(menuInput) == "") exitWith {false};
            GVAR(menuInput) = "";
            true
        };
        case "enter": {
            if (GVAR(menuInput) == "") exitWith {false};
            private _channel = parseNumber GVAR(menuInput);
            GVAR(menuInput) = "";
            if (_channel >= CHANNEL_COUNT) exitWith {
                GVAR(menuMessage) = format ["ERR 0-%1", CHANNEL_COUNT - 1];
                true
            };
            ["setCurrentChannel", _channel] call acre_sys_data_fnc_guiDataEvent;
            GVAR(menuPage) = "home";
            true
        };
        default {false};
    };
};

// Channel name set by the mission (see registerPresets), cut to the space on the display
private _channelData = [_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent;
private _nameIndex = ["label", "name", "description"] findIf {(_channelData getVariable [_x, ""]) != ""};
private _name = ["", (_channelData getVariable (["label", "name", "description"] select (_nameIndex max 0))) select [0, CHANNEL_NAME_LENGTH]] select (_nameIndex != -1);
createHashMapFromArray [
    ["title", "CH"],
    ["line1", [format ["%1 %2", _current, _name], GVAR(menuInput) + "_"] select (GVAR(menuInput) != "")]
]
