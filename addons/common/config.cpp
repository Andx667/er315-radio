#include "script_component.hpp"

class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        author = AUTHOR;
        url = "https://github.com/Andx667/er315-radio";
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {"er315_main", "acre_sys_components", "acre_sys_data", "acre_sys_rack", "acre_sys_radio", "acre_sys_sounds"};
        units[] = {};
        weapons[] = {};
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"
#include "CfgAcreComponents.hpp"
#include "RscRadioDialog.hpp"
