#include "..\script_component.hpp"
/*
 * Author: Andx
 * Updates the radio dialog: LCD (layout and fields of the current menu page, see menuHome, or
 * the boot screen, see startBoot), knob positions, knob tooltips, and the battery picture and its
 * button.
 *
 * Arguments:
 * 0: Radio dialog <DISPLAY> (default: the open radio dialog)
 *
 * Return Value:
 * None
 *
 * Example:
 * [findDisplay 17300] call er315_common_fnc_renderGui
 *
 * Public: No
 */

params [["_display", findDisplay IDD_RADIO, [displayNull]]];

if (isNull _display) exitWith {};

private _radioId = GVAR(currentRadioId);
private _state = [_radioId, "getOnOffState"] call acre_sys_data_fnc_dataEvent;
private _on = _state > 0;
// The boot screen stays on after the radio already works (see startBoot); onKey checks it too
private _bootStart = [_radioId, "getState", "bootStart"] call acre_sys_data_fnc_dataEvent;
GVAR(bootScreen) = _on && {!isNil "_bootStart"} && {CBA_missionTime - _bootStart < BOOT_SCREEN_TIME};
private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
private _volume = [_radioId, "getState", "volume"] call acre_sys_data_fnc_dataEvent;
// Mode switch position: 0 off, 1 RX or low power, 2 PWR (see onKnob); radioOn, so an empty radio keeps its position
private _rxOnly = [_radioId, "getState", "rxOnly"] call acre_sys_data_fnc_dataEvent;
private _switchPower = [_radioId, "getState", "switchPower"] call acre_sys_data_fnc_dataEvent;
private _mode = [0, [2, 1] select ((!isNil "_rxOnly" && {_rxOnly}) || {!isNil "_switchPower" && {_switchPower > 0}})] select (([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) > 0);
private _squelch = [_radioId, "getState", "squelchKnob"] call acre_sys_data_fnc_dataEvent;
if (isNil "_squelch") then {_squelch = 0};

// The dialog's LCD controls, looked up once per dialog (openGui clears the list)
if (GVAR(lcdControls) isEqualTo []) then {
    private _dialog = configFile >> getText (GVAR(currentGuiConfig) >> "er315_dialog") >> "controls";
    {
        private _config = _dialog >> ctrlClassName _x;
        if (getNumber (_config >> "er315_lcd") == 1) then {
            private _format = getText (_config >> "er315_format");
            GVAR(lcdControls) pushBack [_x, getText (_config >> "er315_page"), getText (_config >> "er315_field"), [_format, "%1"] select (_format == ""), getNumber (_config >> "er315_segment"), getText (_config >> "text")];
        };
    } forEach allControls _display;
};
// After the boot screen, the radio shows its home page
if (GVAR(bootScreen)) then {
    GVAR(menuPage) = "home";
    GVAR(menuInput) = "";
    GVAR(menuMessage) = "";
};
// The home page has its own layout; the other pages share the menu layout
private _layout = ["menu", "home"] select (GVAR(menuPage) == "home");
private _fields = createHashMap;
if (GVAR(bootScreen)) then {
    private _elapsed = CBA_missionTime - _bootStart;
    _layout = ["boot", "logo"] select (_elapsed < BOOT_TIME);
    _fields set ["name", getText (([_radioId] call FUNC(getRadioConfig)) >> "name")];
    _fields set ["progress", linearConversion [BOOT_TIME, BOOT_SCREEN_TIME, _elapsed, 0, 1, true]];
};
if (_on && {!GVAR(bootScreen)}) then {
    _fields = ["render"] call (GVAR(menuPages) get GVAR(menuPage));
    _fields set ["number", format ["%1/%2", (GVAR(menuOrder) find GVAR(menuPage)) + 1, count GVAR(menuOrder)]];
    // A message (e.g. a typing error) replaces the page's line until the next key
    if (GVAR(menuMessage) != "") then {_fields set ["line1", GVAR(menuMessage)]};
};
{
    _x params ["_ctrl", "_page", "_field", "_format", "_segment", "_text"];
    private _shown = _on && {_page == _layout};
    _ctrl ctrlShow _shown;
    if (_shown && {_field != ""}) then {
        private _value = _fields getOrDefault [_field, ""];
        switch (true) do {
            case (_segment > 0): {_ctrl ctrlShow (_value >= _segment)};
            case (ctrlType _ctrl == 8): {_ctrl progressSetPosition _value}; // CT_PROGRESS
            // An empty text field shows the control's own text instead (e.g. a caption)
            case (_value isEqualTo ""): {_ctrl ctrlSetText _text};
            default {_ctrl ctrlSetText format [_format, _value]};
        };
    };
} forEach GVAR(lcdControls);

// ACRE2's own tooltip texts, so they read (and translate) like on its radios
(_display displayCtrl IDC_CHANNEL) ctrlSetTooltip format ["%1: %2", localize "STR_ACRE_sys_radio_ui_CurrentChannel", _channel];
(_display displayCtrl IDC_VOLUME) ctrlSetTooltip format ["%1: %2%3", localize "STR_ACRE_sys_radio_ui_CurrentVolume", round (_volume * 100), "%"];
// Knob pictures, one per position (tools/build_models.py gui step)
private _frequency = ([_radioId, "getCurrentChannelData"] call acre_sys_data_fnc_dataEvent) getVariable ["frequencyRX", 0];
// Frequency knobs (radios without channels): the frequency in 25 kHz steps, see onKnob
private _steps = round (_frequency * FREQUENCY_STEPS);
private _knobImages = getText (GVAR(currentGuiConfig) >> "er315_knobImages");
if (_knobImages != "") then {
    {
        _x params ["_idc", "_knob", "_position"];
        (_display displayCtrl _idc) ctrlSetText format [_knobImages, _knob, _position];
    } forEach [
        [IDC_CHANNEL_PICTURE, "channel", _channel],
        [IDC_VOLUME_PICTURE, "volume", round (_volume / VOLUME_STEP)],
        [IDC_POWER_PICTURE, "power", _mode],
        [IDC_SQUELCH_PICTURE, "squelch", _squelch],
        [IDC_MHZ_PICTURE, "mhz", floor (_steps / FREQUENCY_STEPS) - getNumber (GVAR(currentGuiConfig) >> "er315_frequencyMin")],
        [IDC_KHZ100_PICTURE, "khz100", floor ((_steps mod FREQUENCY_STEPS) / 4)],
        [IDC_KHZ_PICTURE, "khz", _steps mod 4]
    ];
};
// Battery picture (radios whose battery shows, from M3TR): shown while a battery is in; changeBattery runs it while animating.
// The battery button (onBattery) takes the battery out or puts the fullest carried one in.
private _batteryButton = _display displayCtrl IDC_BATTERY;
if (!isNull _batteryButton) then {
    private _charge = [_radioId, "getState", "batteryCharge"] call acre_sys_data_fnc_dataEvent;
    if !(GVAR(batteryAnimating)) then {
        (_display displayCtrl IDC_BATTERY_PICTURE) ctrlShow (_charge >= 0);
    };
    private _clickable = GVAR(batteries) && {_radioId in ([acre_player] call FUNC(getCarriedRadios))};
    _batteryButton ctrlShow _clickable;
    if (!_clickable) exitWith {};
    private _battery = getText (([_radioId] call FUNC(getRadioConfig)) >> "er315_battery");
    private _counts = ((magazinesAmmo acre_player) select {(_x select 0) == _battery}) apply {_x select 1};
    private _slot = getText (configFile >> getText (GVAR(currentGuiConfig) >> "er315_dialog") >> "er315_batteryButton") == "slot";
    _batteryButton ctrlSetTooltip (switch (true) do {
        case (_slot && {_charge >= 0}): {format [LLSTRING(RemoveBattery), floor (_charge * 100), "%"]};
        case (_counts isEqualTo []): {LLSTRING(NoSpareBattery)};
        case (_charge >= 0): {format [LLSTRING(SwapBattery), selectMax _counts, "%"]};
        default {format [LLSTRING(InsertBattery), selectMax _counts, "%"]};
    });
};
private _modes = [
    [LLSTRING(Off), LLSTRING(ReceiveOnly), LLSTRING(On)],
    [LLSTRING(Off), LLSTRING(LowPower), LLSTRING(HighPower)]
] select (getNumber (GVAR(currentGuiConfig) >> "er315_lowTransmitPower") > 0);
(_display displayCtrl IDC_POWER) ctrlSetTooltip format ["%1: %2", LLSTRING(Power), _modes select _mode];
{
    (_display displayCtrl _x) ctrlSetTooltip format ["%1 MHz", _frequency toFixed 3];
} forEach [IDC_MHZ, IDC_KHZ100, IDC_KHZ];
private _speaker = [_radioId, "getState", "speaker"] call acre_sys_data_fnc_dataEvent;
(_display displayCtrl IDC_AUDIO) ctrlSetTooltip ([LLSTRING(Headset), LLSTRING(Loudspeaker)] select (!isNil "_speaker" && {_speaker}));
(_display displayCtrl IDC_SQUELCH) ctrlSetTooltip format ["%1: %2", LLSTRING(Squelch), [LLSTRING(Off), LLSTRING(On), LLSTRING(SquelchTone)] select _squelch];
