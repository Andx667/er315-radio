#include "..\script_component.hpp"
/*
 * Author: Andx
 * Handles a key in the radio menu. The current page gets it first (see menuHome); what it doesn't
 * use moves through the pages (GVAR(menuOrder)): "next" and "down", "prev" and "up", "home" and
 * "last", and "clear" goes back to the home page. A page change clears the input. A key with both
 * an action and a digit only types once something is typed, so it still turns the pages of a page
 * that takes digits.
 *
 * Arguments:
 * 0: Action, e.g. "next", "enter", "clear", "up" or "" <STRING>
 * 1: Digit the key types, or "" <STRING>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["next", ""] call er315_common_fnc_menuKey
 *
 * Public: No
 */

params [["_action", "", [""]], ["_digit", "", [""]]];

GVAR(menuMessage) = "";
if (_action != "" && {_digit != ""} && {GVAR(menuInput) == ""}) then {_digit = ""};
if (["key", _action, _digit] call (GVAR(menuPages) get GVAR(menuPage))) exitWith {};

private _order = GVAR(menuOrder);
private _index = _order find GVAR(menuPage);
private _page = switch (_action) do {
    case "next";
    case "down": {_order select ((_index + 1) mod count _order)};
    case "prev";
    case "up": {_order select ((_index - 1 + count _order) mod count _order)};
    case "home";
    case "clear": {_order select 0};
    case "last": {_order select -1};
    default {""};
};
if (_page != "") then {
    GVAR(menuPage) = _page;
    GVAR(menuInput) = "";
};
