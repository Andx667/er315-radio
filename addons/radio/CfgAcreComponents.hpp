class CfgAcreComponents {
    class EGVAR(common,radioBase);
    class EGVAR(common,rackBase);

    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        // Manpack: other players can use it through ACRE2's external radio use
        isPackRadio = 1;
        isDeployable = 0;

        // Receiver: SINAD rating and sensitivity range in dBm, like M3TR Radio Suite's manpacks
        sinadRating = -117;
        sensitivityMin = -117;
        sensitivityMax = -50;

        connectors[] = {
            {"Antenna", CONNECTOR_BNC},
            {"Audio/Data", CONNECTOR_U_283},
            // Connects to the ER-315 vehicle rack (RADIO_CONNECTOR_RACK)
            {"Vehicle", CONNECTOR_ER315_RACK}
        };
        // ACRE2's 1 m VHF whip (the model has no antenna)
        defaultComponents[] = {
            {0, "ACRE_100CM_VHF_BNC"}
        };

        er315_dialog = QGVAR(RadioDialog);
        er315_battery = QGVAR(battery);
        // Battery life in hours while switched on; transmitting drains this many times faster
        er315_batteryLife = 10;
        er315_batteryTransmitFactor = 5;
        er315_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        er315_transmitPower = 5000;
    };

    // Vehicle rack with ACRE2's vehicle whip; the mounted radio transmits with 50 W and opens its
    // normal window. Vehicles get it through their AcreRacks config or ACRE2's API.
    class RACK_CLASS: EGVAR(common,rackBase) {
        name = CSTRING(Rack_DisplayName);
        connectors[] = {
            {"Antenna", CONNECTOR_BNC},
            {"Radio", CONNECTOR_ER315_RACK}
        };
        // ACRE2's vehicle whip, as on its VRC-110
        defaultComponents[] = {
            {0, "ACRE_270CM_VEH_BNC"}
        };
        class er315_radios {
            class RADIO_CLASS {
                transmitPower = 50000;
            };
        };
    };
};
