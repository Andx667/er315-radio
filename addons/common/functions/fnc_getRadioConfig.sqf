#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns the CfgAcreComponents class of a radio, from its unique ID (a CfgWeapons class).
 * Cached per ID, because reception asks for it many times a second.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 *
 * Return Value:
 * Radio component config <CONFIG>
 *
 * Example:
 * ["acre_er315_id_1"] call er315_common_fnc_getRadioConfig
 *
 * Public: No
 */

params [["_radioId", "", [""]]];

GVAR(radioConfigs) getOrDefaultCall [_radioId, {
    private _class = configFile >> "CfgWeapons" >> _radioId;
    if (!isClass _class) then {_class = configFile >> "CfgVehicles" >> _radioId};
    configFile >> "CfgAcreComponents" >> getText (_class >> "acre_baseClass")
}, true]
