#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns the ER315 radios a unit carries, as ACRE2 radio IDs in lower case (ACRE2's spelling, also
 * the names of their entries in ACRE2's radio menu).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Radio IDs <ARRAY>
 *
 * Example:
 * [player] call er315_common_fnc_getCarriedRadios
 *
 * Public: No
 */

params [["_unit", objNull, [objNull]]];

((items _unit) select {
    private _config = configFile >> "CfgWeapons" >> _x;
    getNumber (_config >> "acre_isUnique") == 1
    && {getNumber (configFile >> "CfgAcreComponents" >> getText (_config >> "acre_baseClass") >> "er315_isRadio") == 1}
}) apply {toLower _x}
