#include "script_component.hpp"

class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        author = AUTHOR;
        url = "https://github.com/Andx667/er315-radio";
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {"er315_common", "ace_interact_menu"};
        // Battery swapping uses ACE3 interaction; without ACE3 this addon isn't loaded
        skipWhenMissingDependencies = 1;
        units[] = {};
        weapons[] = {};
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"
