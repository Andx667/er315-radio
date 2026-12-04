#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns all named states. ER315 radios keep no extra states. ACRE2 radio interface.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Event name <STRING>
 * 2: Event data <ANY>
 * 3: Radio data <HASH>
 *
 * Return Value:
 * States <ARRAY>
 *
 * Example:
 * ["acre_er315_id_1", "getStates", nil, _radioData] call er315_common_fnc_getStates
 *
 * Public: No
 */

[]
