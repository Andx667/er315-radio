#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns whether the radio is on or booting (startBoot). A boot ends after BOOT_TIME even if the
 * machine that started it is gone. ACRE2 radio interface. With batteries enabled, a radio that is
 * switched on is still off while its battery is empty or taken out. Radios without er315_battery
 * have no "battery" state and ignore batteries.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Event name <STRING>
 * 2: Event data <ANY>
 * 3: Radio data <HASH>
 *
 * Return Value:
 * 1 if on, RADIO_BOOTING while booting, 0 if off <NUMBER>
 *
 * Example:
 * ["acre_er315_id_1", "getOnOffState", nil, _radioData] call er315_common_fnc_getOnOffState
 *
 * Public: No
 */

params [["_radioId", "", [""]], "", "", "_radioData"];

private _on = _radioData getVariable ["radioOn", 0];
if (_on == RADIO_BOOTING && {CBA_missionTime - (_radioData getVariable ["bootStart", 0]) >= BOOT_TIME}) then {_on = 1};
if (_on == 0 || {!GVAR(batteries)} || {isNil {_radioData getVariable "battery"}} || {(_radioData getVariable ["rackPower", 0]) > 0}) exitWith {_on};
[0, _on] select (([_radioId, _radioData] call FUNC(getBatteryCharge)) > 0)
