class CfgAcreComponents {
    class EGVAR(common,radioBase);

    // Values from the real radio where ACRE2 has a parameter for them, see docs/research.md
    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        isPackRadio = 0;
        isDeployable = 0;

        // Receiver: no published figures, so those of ACRE2's SEM 52 SL, the German squad radio in
        // nearly the same band
        sinadRating = -117;
        sensitivityMin = -117;
        sensitivityMax = -50;

        connectors[] = {
            {"Antenna", CONNECTOR_BNC},
            {"Audio/Data", CONNECTOR_U_283}
        };
        // ACRE2's short SEM 52 whip: 40 cm like the one on the model
        defaultComponents[] = {
            {0, "ACRE_SEM52_SHORT_BNC"}
        };

        er315_dialog = QGVAR(RadioDialog);
        er315_battery = QGVAR(battery);
        // Battery life in hours while switched on; transmitting drains this many times faster
        er315_batteryLife = 10;
        er315_batteryTransmitFactor = 5;
        er315_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        // High and low power
        er315_transmitPower = 1500;
        er315_lowTransmitPower = 500;
        // 400 frequencies, 41.000-50.975 MHz in 25 kHz steps, set with three knobs. It has no
        // channels: in each preset it starts on the ER-315's first channel in its band, and in the
        // two presets that have none, on a frequency of its own.
        er315_frequencyMin = 41;
        er315_frequencyMax = 50.975;
        er315_presetFrequencies[] = {41, 48, 44, 46};
        er315_instantOn = 1;
    };
};
