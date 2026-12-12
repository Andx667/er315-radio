#include "..\script_component.hpp"
/*
 * Author: Andx
 * Turns a knob on the radio dialog: left click turns it up (clockwise), right click down. "power"
 * is the mode switch: 0 (off), RX (receive only, radio state rxOnly, see handlePTTDown) and PWR
 * (on), from M3TR Radio Suite. "squelch" steps 0, SQ and 150Hz (radio state squelchKnob 0-2; 150Hz
 * sends and requires a 150 Hz tone, see applyChannelSettings). On radios with er315_volumeIsPower,
 * volume all the way down switches the radio off. Switching on boots it (startBoot). On radios with
 * er315_lowTransmitPower, "power" has low power in the place of RX (radio state switchPower).
 * "mhz", "khz100" and "khz" tune a radio without channels: whole MHz, 100 kHz and 25 kHz, each
 * knob stopping at its first and last position. "audio" switches between headset and loudspeaker.
 *
 * Arguments:
 * 0: Knob, "channel", "volume", "power", "squelch", "mhz", "khz100", "khz" or "audio" <STRING>
 * 1: Mouse button <NUMBER>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["volume", 0] call er315_common_fnc_onKnob
 *
 * Public: No
 */

params [["_knob", "", [""]], ["_button", 0, [0]]];

private _step = [1, -1] select (_button == 1);
private _radioId = GVAR(currentRadioId);

switch (_knob) do {
    case "volume": {
        private _volume = [_radioId, "getState", "volume"] call acre_sys_data_fnc_dataEvent;
        // Snap to whole knob steps, so a default volume between steps can't land just above off
        private _new = (((round (_volume / VOLUME_STEP) + _step) * VOLUME_STEP) max 0) min 1;
        if (_new == _volume) exitWith {};
        ["setVolume", _new] call acre_sys_data_fnc_guiDataEvent;
        if (getNumber (([_radioId] call FUNC(getRadioConfig)) >> "er315_volumeIsPower") == 1) then {
            // Allow for float rounding: anything below half a step is the off position
            // Only a change counts, so turning the volume further up doesn't restart the boot.
            private _on = _new > VOLUME_STEP / 2;
            private _wasOn = ([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) > 0;
            if (_on isEqualTo _wasOn) exitWith {};
            if (_on) then {
                [_radioId] call FUNC(startBoot);
            } else {
                ["setOnOffState", 0] call acre_sys_data_fnc_guiDataEvent;
            };
        };
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], _new ^ 3, false] call acre_sys_sounds_fnc_playSound;
    };
    case "channel": {
        private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
        private _new = ((_channel + _step) max 0) min (CHANNEL_COUNT - 1);
        if (_new == _channel) exitWith {};
        ["setCurrentChannel", _new] call acre_sys_data_fnc_guiDataEvent;
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    };
    case "power": {
        // 0, RX (or low power), PWR. Switching on from 0 passes RX first, like the real switch. radioOn, not
        // getOnOffState: a radio with an empty battery reports off but is switched on.
        private _on = ([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) > 0;
        private _rxOnly = [_radioId, "getState", "rxOnly"] call acre_sys_data_fnc_dataEvent;
        private _switchPower = [_radioId, "getState", "switchPower"] call acre_sys_data_fnc_dataEvent;
        private _position = [0, [2, 1] select ((!isNil "_rxOnly" && {_rxOnly}) || {!isNil "_switchPower" && {_switchPower > 0}})] select _on;
        private _new = ((_position + _step) max 0) min 2;
        if (_new == _position) exitWith {};
        if (_new > 0) then {
            private _lowPower = getNumber (([_radioId] call FUNC(getRadioConfig)) >> "er315_lowTransmitPower");
            private _state = [["rxOnly", _new == 1], ["switchPower", [0, _lowPower] select (_new == 1)]] select (_lowPower > 0);
            [_radioId, "setState", _state] call acre_sys_data_fnc_dataEvent;
        };
        if (_new == 0) then {["setOnOffState", 0] call acre_sys_data_fnc_guiDataEvent};
        if (_new > 0 && {!_on}) then {[_radioId] call FUNC(startBoot)};
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    };
    case "squelch": {
        private _squelch = [_radioId, "getState", "squelchKnob"] call acre_sys_data_fnc_dataEvent;
        if (isNil "_squelch") then {_squelch = 0};
        private _new = ((_squelch + _step) max 0) min 2;
        if (_new == _squelch) exitWith {};
        [_radioId, "setState", ["squelchKnob", _new]] call acre_sys_data_fnc_dataEvent;
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    };
    case "mhz";
    case "khz100";
    case "khz": {
        private _config = [_radioId] call FUNC(getRadioConfig);
        private _frequency = ([_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent) getVariable ["frequencyRX", 0];
        // In whole 25 kHz steps; dividing them by 40 gives the same number as typing the frequency
        private _steps = round (_frequency * FREQUENCY_STEPS);
        private _new = _steps + _step * (switch (_knob) do {
            case "mhz": {FREQUENCY_STEPS};
            case "khz100": {4};
            default {1};
        });
        // The small knobs don't carry over into the next one, they stop
        if (_knob == "khz100" && {floor (_new / FREQUENCY_STEPS) != floor (_steps / FREQUENCY_STEPS)}) exitWith {};
        if (_knob == "khz" && {floor (_new / 4) != floor (_steps / 4)}) exitWith {};
        _new = _new / FREQUENCY_STEPS;
        if (_new < getNumber (_config >> "er315_frequencyMin") || {_new > getNumber (_config >> "er315_frequencyMax")}) exitWith {};
        [_radioId, [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent, _new] call FUNC(setFrequency);
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    };
    case "audio": {
        private _speaker = [_radioId, "getState", "speaker"] call acre_sys_data_fnc_dataEvent;
        [_radioId, "setState", ["speaker", isNil "_speaker" || {!_speaker}]] call acre_sys_data_fnc_dataEvent;
        ["Acre_GenericClick", [0, 0, 0], [0, 0, 0], 1, false] call acre_sys_sounds_fnc_playSound;
    };
};

[] call FUNC(renderGui);
