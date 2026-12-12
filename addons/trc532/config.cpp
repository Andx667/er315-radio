#include "script_component.hpp"
#include "\z\er315\addons\main\script_radio_ids.hpp"

class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        author = AUTHOR;
        url = "https://github.com/Andx667/er315-radio";
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {"er315_common", "acre_sys_antenna"};
        units[] = {QGVAR(item)};
        weapons[] = {QUOTE(RADIO_CLASS)};
        VERSION_CONFIG;
    };
};

#include "CfgAcreComponents.hpp"
#include "CfgMagazines.hpp"
#include "CfgVehicles.hpp"
#include "CfgWeapons.hpp"
#include "RscRadioDialog.hpp"
