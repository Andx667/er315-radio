class CfgWeapons {
    class CBA_MiscItem_ItemInfo;
    class ACRE_BaseRadio;

    // ACRE2 radio. The matching CfgAcreComponents class has the same name.
    class RADIO_CLASS: ACRE_BaseRadio {
        author = AUTHOR;
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(DisplayName);
        useActionTitle = CSTRING(DisplayName);
        descriptionShort = CSTRING(DescriptionShort);
        model = QPATHTOF(data\er315_trc532.p3d);
        picture = QPATHTOF(data\ui\er315_trc532_ca.paa);
        // ACE3 arsenal stats, shown by ACRE2's ace_interact: band in Hz, power in mW, range as
        // text like ACRE2's own radios
        acre_arsenalStats_frequencyMin = 41e6;
        acre_arsenalStats_frequencyMax = 50.975e6;
        acre_arsenalStats_transmitPower = 1500;
        acre_arsenalStats_effectiveRange = "2-4km";
        acre_arsenalStats_externalSpeaker = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // 1.9 kg with its battery, a large handheld
            mass = 30;
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    ER315_RADIO_IDS(ACRE_ER315_TRC532)
};
