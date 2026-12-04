#define COMPONENT radio
#define COMPONENT_BEAUTIFIED Radio
#include "\z\er315\addons\main\script_mod.hpp"
#include "\z\er315\addons\main\script_macros.hpp"
#include "\z\er315\addons\common\script_radio.hpp"

// The radio item and ACRE2 component, and the vehicle rack. ACRE2 only looks at inventory items
// and racks whose classname starts with "ACRE" (sys_core getGear, sys_server masterIdTracker), so
// they can't use the er315_ prefix. Battery and ground item keep it.
#define RADIO_CLASS ACRE_ER315
#define RACK_CLASS ACRE_ER315_RACK
