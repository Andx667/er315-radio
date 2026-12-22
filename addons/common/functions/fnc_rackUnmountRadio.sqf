#include "..\script_component.hpp"
/*
 * Author: Andx
 * Unmounts a radio from a ER315 rack: the radio goes back to its own transmit power. ACRE2 rack interface.
 *
 * Arguments:
 * 0: Rack ID <STRING>
 * 1: Event name <STRING>
 * 2: Radio ID <STRING>
 * 3: Rack data <HASH>
 * 4: Event came from another machine <BOOL> (default: false)
 *
 * Return Value:
 * None
 *
 * Example:
 * ["acre_er315_rack_id_1", "unmountRadio", "acre_er315_id_1"] call er315_common_fnc_rackUnmountRadio
 *
 * Public: No
 */

params ["", "", ["_radioId", "", [""]], "", ["_remote", false, [false]]];

// ACRE2 runs this event on every machine; radio states are synced, so only the machine where
// the radio was unmounted sets them.
if (_remote) exitWith {};

// Back on its battery from now on
[_radioId] call FUNC(updateBattery);
[_radioId, "setStateCritical", ["rackPower", 0]] call acre_sys_data_fnc_dataEvent;
