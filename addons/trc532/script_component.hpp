#define COMPONENT trc532
#define COMPONENT_BEAUTIFIED TRC 532-4
#include "\z\er315\addons\main\script_mod.hpp"
#include "\z\er315\addons\main\script_macros.hpp"
#include "\z\er315\addons\common\script_radio.hpp"

// The radio item and ACRE2 component. ACRE2 only looks at inventory items whose classname starts
// with "ACRE" (sys_core getGear, sys_server masterIdTracker), so it can't use the er315_ prefix.
// Battery and ground item keep it.
#define RADIO_CLASS ACRE_ER315_TRC532
