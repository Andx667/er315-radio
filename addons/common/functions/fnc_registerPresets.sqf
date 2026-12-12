#include "..\script_component.hpp"
/*
 * Author: Andx
 * Registers the four ACRE2 presets of a radio: the channel plan (7 VHF FM channels per
 * preset, see script_component.hpp), each preset on separate frequencies so modules can give
 * each side its own preset. A radio without channels (er315_presetFrequencies[]) gets one channel
 * per preset, on that frequency.
 *
 * Arguments:
 * 0: Radio class <STRING>
 * 1: Transmit power in mW <NUMBER>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["ACRE_ER315", 4000] call er315_common_fnc_registerPresets
 *
 * Public: No
 */

params [["_radioClass", "", [""]], ["_power", 0, [0]]];

private _presetFrequencies = getArray (configFile >> "CfgAcreComponents" >> _radioClass >> "er315_presetFrequencies");

{
    private _presetIndex = _forEachIndex;
    private _channels = [];
    for "_i" from 0 to ([CHANNEL_COUNT - 1, 0] select (_presetFrequencies isNotEqualTo [])) do {
        private _channel = call acre_main_fnc_fastHashCreate;
        private _frequency = _presetFrequencies param [_presetIndex, PRESET_BASE_FREQUENCY + _presetIndex * PRESET_SPACING + _i * CHANNEL_SPACING];
        {
            _channel setVariable _x;
        } forEach [
            ["mode", "singleChannel"],
            ["frequencyTX", _frequency],
            ["frequencyRX", _frequency],
            ["power", _power],
            ["modulation", "FM"],
            ["encryption", 0],
            ["TEK", ""],
            ["trafficRate", 16],
            ["syncLength", 256],
            ["CTCSSTx", 0],
            ["CTCSSRx", 0],
            ["squelch", 0],
            // Channel name for missions (acre_api_fnc_setPresetChannelField, ACRE2's Name Channels
            // module). It only sets fields a channel already has and maps the field name only for
            // ACRE2's own radios, so all three names it uses are here; see getChannelDescription.
            ["label", ""],
            ["name", ""],
            ["description", ""]
        ];
        _channels pushBack _channel;
    };
    private _presetData = call acre_main_fnc_fastHashCreate;
    _presetData setVariable ["channels", _channels];
    [_radioClass, _x, _presetData] call acre_sys_data_fnc_registerRadioPreset;
} forEach ["default", "default2", "default3", "default4"];
