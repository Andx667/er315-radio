class CfgVehicles {
    class Item_Base_F;
    class ACRE_BaseRack;

    // The radio lying on the ground, to place in Eden or Zeus and pick up
    class GVAR(item): Item_Base_F {
        author = AUTHOR;
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(DisplayName);
        vehicleClass = "Items";
        editorCategory = "EdCat_Equipment";
        editorSubcategory = "EdSubcat_InventoryItems";
        class TransportItems {
            class RADIO_CLASS {
                name = QUOTE(RADIO_CLASS);
                count = 1;
            };
        };
    };

    // Vehicle rack (see CfgAcreComponents.hpp). Vehicles get racks through their AcreRacks
    // config or ACRE2's API; this mod adds none by default.
    class RACK_CLASS: ACRE_BaseRack {
        author = AUTHOR;
        displayName = CSTRING(Rack_DisplayName);
    };

    ER315_RADIO_IDS(ACRE_ER315_RACK)
};
