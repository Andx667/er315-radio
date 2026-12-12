#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns the text ACRE2 shows for the radio, e.g. in the radio list and transmission hint. ACRE2 radio interface.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Event name <STRING>
 * 2: Event data <ANY>
 * 3: Radio data <HASH>
 *
 * Return Value:
 * Description <STRING>
 *
 * Example:
 * ["acre_er315_id_1", "getChannelDescription", nil, _radioData] call er315_common_fnc_getChannelDescription
 *
 * Public: No
 */

params [["_radioId", "", [""]]];

// Channel name set by the mission (see registerPresets), else "Channel <n>"
private _channelData = [_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent;
private _index = ["label", "name", "description"] findIf {(_channelData getVariable [_x, ""]) != ""};
if (_index != -1) exitWith {
    _channelData getVariable (["label", "name", "description"] select _index)
};

// A radio without channels goes by its frequency
if (getArray (([_radioId] call FUNC(getRadioConfig)) >> "er315_presetFrequencies") isNotEqualTo []) exitWith {
    format ["%1 MHz", (_channelData getVariable ["frequencyRX", 0]) toFixed 3]
};

private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
// Channels are numbered 0-6 like the channel knob
format [LLSTRING(ChannelDescription), _channel]
