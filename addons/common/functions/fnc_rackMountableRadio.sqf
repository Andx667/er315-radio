#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns whether a radio can be mounted in an ER-315 rack: the rack is empty and has an entry for the radio in its er315_radios class. ACRE2 rack interface.
 *
 * Arguments:
 * 0: Rack ID <STRING>
 * 1: Event name <STRING>
 * 2: Radio ID <STRING>
 *
 * Return Value:
 * Mountable <BOOL>
 *
 * Example:
 * ["acre_er315_rack_id_1", "mountableRadio", "acre_er315_id_1"] call er315_common_fnc_rackMountableRadio
 *
 * Public: No
 */

params [["_rackId", "", [""]], "", ["_radioId", "", [""]]];

if (([_rackId] call acre_sys_rack_fnc_getMountedRadio) != "") exitWith {false};

// A radio ID, or a radio class when a rack is set up with its radio already mounted
private _baseClass = getText (configFile >> "CfgWeapons" >> _radioId >> "acre_baseClass");
if (_baseClass == "") then {_baseClass = _radioId};

isClass (([_rackId] call FUNC(getRadioConfig)) >> "er315_radios" >> _baseClass)
