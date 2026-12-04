#include "gui_layout.hpp"

class RscPicture;
class EGVAR(common,LcdText);
class EGVAR(common,LcdBar);
class EGVAR(common,KeyArea);
class EGVAR(common,KeyPressed);
class EGVAR(common,Knob);
class EGVAR(common,RadioDialog);

// Positions come from gui_layout.hpp (fractions of the picture box, see common's
// script_radio.hpp). The region names are written out: the preprocessor doesn't expand
// pasted macro names.
#define LCD_BOX_X BOX_X
#define LCD_BOX_Y BOX_Y
#define LCD_BOX_W BOX_W
#define LCD_BOX_H BOX_H
#define LCD_DISPLAY_X GUI_DISPLAY_X
#define LCD_DISPLAY_Y GUI_DISPLAY_Y
#define LCD_DISPLAY_W GUI_DISPLAY_W
#define LCD_DISPLAY_H GUI_DISPLAY_H

class GVAR(RadioDialog): EGVAR(common,RadioDialog) {
    er315_keys[] = GUI_KEYS;
    // ▲ and → turn the pages (on the home page ▲ steps through the channels), MENU deletes a
    // digit or goes home, ENTR confirms (see common's menuKey). MODE, AUTH, SERV, ALRT, HLC and
    // the light key have no use here.
    er315_keyActions[] = {
        {"mode", "", ""}, {"1", "", "1"}, {"2", "", "2"}, {"3", "", "3"}, {"light", "", ""},
        {"auth", "", ""}, {"4", "", "4"}, {"5", "", "5"}, {"6", "", "6"}, {"alrt", "", ""},
        {"serv", "", ""}, {"7", "", "7"}, {"8", "", "8"}, {"9", "", "9"}, {"hlc", "", ""},
        {"menu", "clear", ""}, {"up", "up", ""}, {"0", "", "0"}, {"next", "next", ""}, {"entr", "enter", ""}
    };
    // The battery doesn't show: the button on the 24 V socket puts the fullest spare in
    er315_batteryButton = "swap";
    class controlsBackground {
        class Radio: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\er315_radio_gui_ca.paa);
            x = QUOTE(BOX_X);
            y = QUOTE(BOX_Y);
            w = QUOTE(BOX_W);
            h = QUOTE(BOX_H);
        };
    };

    class controls {
        // LCD, one line: the channel, R or T while receiving or transmitting, the frequency
        class LcdChannel: EGVAR(common,LcdText) {LCD_POS(0.04,0.15,0.08,0.7); er315_field = "channel";};
        class LcdRxTx: EGVAR(common,LcdText) {LCD_POS(0.14,0.15,0.08,0.7); er315_field = "rxtx";};
        class LcdFrequency: EGVAR(common,LcdText) {LCD_POS(0.26,0.15,0.7,0.7); style = 1; er315_field = "frequency";};

        // Menu pages: a short title and the page's value
        class MenuTitle: EGVAR(common,LcdText) {LCD_POS(0.04,0.15,0.22,0.7); er315_page = "menu"; er315_field = "title";};
        class MenuLine1: MenuTitle {LCD_POS(0.26,0.15,0.7,0.7); style = 1; er315_field = "line1";};

        // Boot screen: the name, then a progress bar
        class BootLogo: EGVAR(common,LcdText) {LCD_POS(0.04,0.15,0.92,0.7); style = 2; er315_page = "logo"; text = "ER-315";};
        class BootProgress: EGVAR(common,LcdBar) {LCD_POS(0.08,0.3,0.84,0.4); er315_page = "boot"; er315_field = "progress";};

        // Keys: the shade under the invisible key area over the keypad
        class KeyPressed: EGVAR(common,KeyPressed) {};
        class Keys: EGVAR(common,KeyArea) {
            x = QUOTE(BOX_X + GUI_KEYPAD_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_KEYPAD_Y * BOX_H);
            w = QUOTE(GUI_KEYPAD_W * BOX_W);
            h = QUOTE(GUI_KEYPAD_H * BOX_H);
        };

        // Knob pictures (one per position, set by renderGui) under the invisible knob buttons, at their
        // starting positions: channel 0, volume 0.8, PWR, squelch 0
        class ChannelPicture: RscPicture {
            idc = IDC_CHANNEL_PICTURE;
            text = QPATHTOF(data\ui\knobs\channel_0_ca.paa);
            x = QUOTE(BOX_X + GUI_CHANNEL_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_CHANNEL_Y * BOX_H);
            w = QUOTE(GUI_CHANNEL_W * BOX_W);
            h = QUOTE(GUI_CHANNEL_H * BOX_H);
        };
        class VolumePicture: RscPicture {
            idc = IDC_VOLUME_PICTURE;
            text = QPATHTOF(data\ui\knobs\volume_4_ca.paa);
            x = QUOTE(BOX_X + GUI_VOLUME_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_VOLUME_Y * BOX_H);
            w = QUOTE(GUI_VOLUME_W * BOX_W);
            h = QUOTE(GUI_VOLUME_H * BOX_H);
        };
        class PowerPicture: RscPicture {
            idc = IDC_POWER_PICTURE;
            text = QPATHTOF(data\ui\knobs\power_2_ca.paa);
            x = QUOTE(BOX_X + GUI_POWER_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_POWER_Y * BOX_H);
            w = QUOTE(GUI_POWER_W * BOX_W);
            h = QUOTE(GUI_POWER_H * BOX_H);
        };
        class SquelchPicture: RscPicture {
            idc = IDC_SQUELCH_PICTURE;
            text = QPATHTOF(data\ui\knobs\squelch_0_ca.paa);
            x = QUOTE(BOX_X + GUI_SQUELCH_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_SQUELCH_Y * BOX_H);
            w = QUOTE(GUI_SQUELCH_W * BOX_W);
            h = QUOTE(GUI_SQUELCH_H * BOX_H);
        };

        // The 24 V socket K: puts the fullest spare battery in (common's onBattery)
        class BatteryButton: EGVAR(common,Knob) {
            idc = IDC_BATTERY;
            x = QUOTE(BOX_X + GUI_BATTERY_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_BATTERY_Y * BOX_H);
            w = QUOTE(GUI_BATTERY_W * BOX_W);
            h = QUOTE(GUI_BATTERY_H * BOX_H);
            onMouseButtonUp = QUOTE(_this call EFUNC(common,onBattery));
        };
        // G: channels 0-6
        class ChannelKnob: EGVAR(common,Knob) {
            idc = IDC_CHANNEL;
            x = QUOTE(BOX_X + GUI_CHANNEL_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_CHANNEL_Y * BOX_H);
            w = QUOTE(GUI_CHANNEL_W * BOX_W);
            h = QUOTE(GUI_CHANNEL_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('channel',_this select 1)] call EFUNC(common,onKnob));
        };
        // E: volume
        class VolumeKnob: EGVAR(common,Knob) {
            idc = IDC_VOLUME;
            x = QUOTE(BOX_X + GUI_VOLUME_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_VOLUME_Y * BOX_H);
            w = QUOTE(GUI_VOLUME_W * BOX_W);
            h = QUOTE(GUI_VOLUME_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('volume',_this select 1)] call EFUNC(common,onKnob));
        };
        // F: mode switch 0 / RX / PWR
        class PowerKnob: EGVAR(common,Knob) {
            idc = IDC_POWER;
            x = QUOTE(BOX_X + GUI_POWER_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_POWER_Y * BOX_H);
            w = QUOTE(GUI_POWER_W * BOX_W);
            h = QUOTE(GUI_POWER_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('power',_this select 1)] call EFUNC(common,onKnob));
        };
        // D: squelch 0 / SQ / 150Hz
        class SquelchKnob: EGVAR(common,Knob) {
            idc = IDC_SQUELCH;
            x = QUOTE(BOX_X + GUI_SQUELCH_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_SQUELCH_Y * BOX_H);
            w = QUOTE(GUI_SQUELCH_W * BOX_W);
            h = QUOTE(GUI_SQUELCH_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('squelch',_this select 1)] call EFUNC(common,onKnob));
        };
    };
};

#undef LCD_BOX_X
#undef LCD_BOX_Y
#undef LCD_BOX_W
#undef LCD_BOX_H
#undef LCD_DISPLAY_X
#undef LCD_DISPLAY_Y
#undef LCD_DISPLAY_W
#undef LCD_DISPLAY_H
