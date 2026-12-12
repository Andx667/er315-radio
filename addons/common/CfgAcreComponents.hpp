class CfgAcreComponents {
    class ACRE_BaseRadio;
    class ACRE_BaseRack;

    // Intermediate class so Interfaces below can inherit ACRE_BaseRadio's fallback entries
    class GVAR(radioBase0): ACRE_BaseRadio {
        class Interfaces;
    };

    // Base of every ER-315 radio: wires ACRE2's interfaces to the common functions. A radio
    // inherits this and sets its name, receiver, connectors, default antenna and:
    //   er315_dialog            - its dialog class (see RscRadioDialog.hpp)
    //   er315_transmitPower     - transmit power in mW, for its presets
    //   er315_lowTransmitPower  - transmit power in mW of its power switch's low position, which takes
    //                             the place of RX (onKnob "power"); 0: the switch has RX
    //   er315_presetFrequencies[] - for a radio without channels: the one frequency (MHz) it starts on
    //                             in each of the four presets, instead of the channel plan
    //   er315_frequencyMin, er315_frequencyMax - what its frequency knobs cover (MHz)
    //   er315_instantOn         - 1 if it works as soon as it is switched on (no boot)
    //   er315_volumeIsPower     - 1 if turning the volume to zero switches the radio off
    //   er315_knobImages        - format string for its knob pictures, %1 knob, %2 position
    //   er315_battery           - its battery (CfgMagazines, round count = charge in percent)
    //   er315_batteryLife       - battery life in hours while on, default of its CBA setting
    //   er315_batteryTransmitFactor - how many times faster transmitting drains the battery
    class GVAR(radioBase): GVAR(radioBase0) {
        isAcre = 1;
        er315_isRadio = 1;
        er315_dialog = "";
        er315_transmitPower = 5000;
        er315_lowTransmitPower = 0;
        er315_presetFrequencies[] = {};
        er315_frequencyMin = 0;
        er315_frequencyMax = 0;
        er315_instantOn = 0;
        er315_volumeIsPower = 0;
        er315_knobImages = "";
        er315_battery = "";
        er315_batteryLife = 10;
        er315_batteryTransmitFactor = 1;

        class InterfaceClasses {
            CfgAcreDataInterface = "DefaultRadioInterface";
            CfgAcreInteractInterface = "DefaultRadioInterface";
            CfgAcreTransmissionInterface = "DefaultRadioInterface";
            CfgAcrePhysicalInterface = "DefaultRadioInterface";
        };

        class Interfaces: Interfaces {
            class CfgAcreDataInterface {
                initializeComponent = QFUNC(initializeRadio);

                getState = QFUNC(getState);
                setState = QFUNC(setState);
                setStateCritical = QFUNC(setState);
                getStates = QFUNC(getStates);

                getVolume = QFUNC(getVolume);
                setVolume = QFUNC(setVolume);
                getSpatial = QFUNC(getSpatial);
                setSpatial = QFUNC(setSpatial);
                getOnOffState = QFUNC(getOnOffState);
                setOnOffState = QFUNC(setOnOffState);

                getCurrentChannel = QFUNC(getCurrentChannel);
                setCurrentChannel = QFUNC(setCurrentChannel);
                getChannelData = QFUNC(getChannelData);
                getCurrentChannelData = QFUNC(getCurrentChannelData);
                setChannelData = QFUNC(setChannelData);

                getChannelDescription = QFUNC(getChannelDescription);
                getListInfo = QFUNC(getChannelDescription);

                isExternalAudio = QFUNC(isExternalAudio);
                getExternalAudioPosition = QFUNC(getExternalAudioPosition);
            };

            class CfgAcrePhysicalInterface {
                getExternalAudioPosition = QFUNC(getExternalAudioPosition);
            };

            class CfgAcreTransmissionInterface {
                handleBeginTransmission = QFUNC(handleBeginTransmission);
                handleEndTransmission = QFUNC(handleEndTransmission);
                handleSignalData = QFUNC(handleSignalData);
                handleMultipleTransmissions = QFUNC(handleMultipleTransmissions);
                handlePTTDown = QFUNC(handlePTTDown);
                handlePTTUp = QFUNC(handlePTTUp);
            };

            class CfgAcreInteractInterface {
                openGui = QFUNC(openGui);
                closeGui = QFUNC(closeGui);
            };
        };
    };

    // Base of every ER-315 vehicle rack (from M3TR Radio Suite). State, initialisation and antenna
    // handling are ACRE2's own rack functions (as its VRC racks use them); mounting is ours. A rack
    // inherits this and sets its name, connectors[] ({"Antenna", ...}, {"Radio",
    // CONNECTOR_ER315_RACK}), default antenna and a class er315_radios with one class per radio it
    // takes, named after the radio, holding:
    //   transmitPower   - transmit power in mW of that radio while mounted
    class GVAR(rackBase0): ACRE_BaseRack {
        class Interfaces;
    };

    class GVAR(rackBase): GVAR(rackBase0) {
        er315_isRack = 1;
        class er315_radios {};

        class InterfaceClasses {
            CfgAcreDataInterface = "DefaultRackInterface";
            CfgAcreInteractInterface = "DefaultRadioInterface";
            CfgAcreTransmissionInterface = "DefaultRadioInterface";
            CfgAcrePhysicalInterface = "DefaultRadioInterface";
        };

        class Interfaces: Interfaces {
            class CfgAcreDataInterface {
                getState = "acre_sys_rack_fnc_getState";
                setState = "acre_sys_rack_fnc_setState";
                handleComponentMessage = "acre_sys_data_fnc_noApiSystemFunction";

                // ACRE2's initializeRack, with the rack's own defaultComponents[] (its antenna) when
                // the vehicle's rack entry gives none
                initializeComponent = QFUNC(rackInitialize);

                attachComponent = "acre_sys_rack_fnc_attachComponent";
                // ACRE2's system handler does the detaching; an empty entry skips the rack-specific
                // call instead of logging a "not defined" warning on every unmount
                detachComponent = "";
                mountableRadio = QFUNC(rackMountableRadio);
                mountRadio = QFUNC(rackMountRadio);
                unmountRadio = QFUNC(rackUnmountRadio);
            };
        };
    };
};
