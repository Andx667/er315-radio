#include "..\script_component.hpp"
/*
 * Author: Andx
 * Sets a channel's frequency on a radio: the radio's "frequencies" state, synced to every machine
 * and JIP, which applyChannelSettings reads (the F page and the frequency knobs).
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Channel index, from 0 <NUMBER>
 * 2: Frequency in MHz <NUMBER>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["acre_er315_id_1", 0, 45.5] call er315_common_fnc_setFrequency
 *
 * Public: No
 */

params [["_radioId", "", [""]], ["_channel", 0, [0]], ["_frequency", 0, [0]]];

private _frequencies = [_radioId, "getState", "frequencies"] call acre_sys_data_fnc_dataEvent;
if (isNil "_frequencies") then {_frequencies = []};
_frequencies = (_frequencies select {_x select 0 != _channel}) + [[_channel, _frequency]];
[_radioId, "setState", ["frequencies", _frequencies]] call acre_sys_data_fnc_dataEvent;
