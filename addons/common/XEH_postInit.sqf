#include "script_component.hpp"

if (!hasInterface) exitWith {};

// ACRE2's generic radio sounds, used for PTT, reception and knob clicks
{
    [_x] call acre_sys_sounds_fnc_loadSound;
} forEach ["Acre_GenericBeep", "Acre_GenericBeepLow", "Acre_GenericClick", "Acre_GenericClickOn", "Acre_GenericClickOff"];

// Tells the player when a radio's battery runs empty. The charge is worked out from the radio data
// when needed (see fnc_getBatteryCharge), so nothing fires at that moment: check every few seconds.
["CBA_settingsInitialized", {
    if (!GVAR(batteries)) exitWith {};
    GVAR(emptyRadios) = [];
    [FUNC(checkBatteries), BATTERY_CHECK_INTERVAL] call CBA_fnc_addPerFrameHandler;
}] call CBA_fnc_addEventHandler;
