#include "gui_layout.hpp"
#include "gui_layout_top.hpp"

class RscPicture;
class EGVAR(common,Knob);
class EGVAR(common,RadioDialog);

// Two pictures: the radio's front, its whip running out of the top of the screen, and right of it
// the top with the frequency knobs, as the player sees it looking down at the radio. Positions come
// from gui_layout.hpp and gui_layout_top.hpp (fractions of their picture).
// The front picture is twice as high as wide, the top picture twice as wide as high and as wide as
// the front one is high: 90 % of the screen height, less where the two don't fit side by side.
// pixelW / pixelH keeps their shape on every aspect ratio. Each picture has an empty margin (16 % of
// the front's width, 13 % of the top's), so the two together are 1.29 times as wide as high.
#define FRONT_H ((0.9 * safeZoneH) min (0.95 * safeZoneW * pixelH / pixelW / 1.29))
#define FRONT_W (FRONT_H / 2 * pixelW / pixelH)
#define FRONT_X (0.5 - 1.45 * FRONT_W)
#define FRONT_Y safeZoneY
#define TOP_H (FRONT_H / 2)
#define TOP_W (FRONT_H * pixelW / pixelH)
#define TOP_X (FRONT_X + FRONT_W)
#define TOP_Y FRONT_Y

class GVAR(RadioDialog): EGVAR(common,RadioDialog) {
    er315_batteryFrames = GUI_BATTERY_FRAMES;
    er315_batteryButton = "slot";

    class controlsBackground {
        class Radio: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\er315_trc532_gui_ca.paa);
            x = QUOTE(FRONT_X);
            y = QUOTE(FRONT_Y);
            w = QUOTE(FRONT_W);
            h = QUOTE(FRONT_H);
        };
        class Top: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\er315_trc532_top_gui_ca.paa);
            x = QUOTE(TOP_X);
            y = QUOTE(TOP_Y);
            w = QUOTE(TOP_W);
            h = QUOTE(TOP_H);
        };
        // The front picture shows neither whip nor battery
        class Antenna: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\knobs\antenna_overlay_0_ca.paa);
            x = QUOTE(FRONT_X + GUI_ANTENNA_OVERLAY_X * FRONT_W);
            y = QUOTE(FRONT_Y + GUI_ANTENNA_OVERLAY_Y * FRONT_H);
            w = QUOTE(GUI_ANTENNA_OVERLAY_W * FRONT_W);
            h = QUOTE(GUI_ANTENNA_OVERLAY_H * FRONT_H);
        };
        // Shown while a battery is in; slides off and on when it is swapped (common's changeBattery).
        // Its region reaches below the front picture.
        class Battery: RscPicture {
            idc = IDC_BATTERY_PICTURE;
            text = QPATHTOF(data\ui\knobs\battery_0_ca.paa);
            x = QUOTE(FRONT_X + GUI_BATTERY_X * FRONT_W);
            y = QUOTE(FRONT_Y + GUI_BATTERY_Y * FRONT_H);
            w = QUOTE(GUI_BATTERY_W * FRONT_W);
            h = QUOTE(GUI_BATTERY_H * FRONT_H);
        };
    };

    class controls {
        // Knob pictures (one per position, set by renderGui) under the invisible knob buttons, at their
        // starting positions: volume 0.8, high power, 41.000 MHz
        class VolumePicture: RscPicture {
            idc = IDC_VOLUME_PICTURE;
            text = QPATHTOF(data\ui\knobs\volume_4_ca.paa);
            x = QUOTE(FRONT_X + GUI_VOLUME_X * FRONT_W);
            y = QUOTE(FRONT_Y + GUI_VOLUME_Y * FRONT_H);
            w = QUOTE(GUI_VOLUME_W * FRONT_W);
            h = QUOTE(GUI_VOLUME_H * FRONT_H);
        };
        class PowerPicture: RscPicture {
            idc = IDC_POWER_PICTURE;
            text = QPATHTOF(data\ui\knobs\power_2_ca.paa);
            x = QUOTE(FRONT_X + GUI_POWER_X * FRONT_W);
            y = QUOTE(FRONT_Y + GUI_POWER_Y * FRONT_H);
            w = QUOTE(GUI_POWER_W * FRONT_W);
            h = QUOTE(GUI_POWER_H * FRONT_H);
        };
        class KhzPicture: RscPicture {
            idc = IDC_KHZ_PICTURE;
            text = QPATHTOF(data\ui\knobs\khz_0_ca.paa);
            x = QUOTE(TOP_X + GUI_TOP_KHZ_X * TOP_W);
            y = QUOTE(TOP_Y + GUI_TOP_KHZ_Y * TOP_H);
            w = QUOTE(GUI_TOP_KHZ_W * TOP_W);
            h = QUOTE(GUI_TOP_KHZ_H * TOP_H);
        };
        class Khz100Picture: RscPicture {
            idc = IDC_KHZ100_PICTURE;
            text = QPATHTOF(data\ui\knobs\khz100_0_ca.paa);
            x = QUOTE(TOP_X + GUI_TOP_KHZ100_X * TOP_W);
            y = QUOTE(TOP_Y + GUI_TOP_KHZ100_Y * TOP_H);
            w = QUOTE(GUI_TOP_KHZ100_W * TOP_W);
            h = QUOTE(GUI_TOP_KHZ100_H * TOP_H);
        };
        class MhzPicture: RscPicture {
            idc = IDC_MHZ_PICTURE;
            text = QPATHTOF(data\ui\knobs\mhz_0_ca.paa);
            x = QUOTE(TOP_X + GUI_TOP_MHZ_X * TOP_W);
            y = QUOTE(TOP_Y + GUI_TOP_MHZ_Y * TOP_H);
            w = QUOTE(GUI_TOP_MHZ_W * TOP_W);
            h = QUOTE(GUI_TOP_MHZ_H * TOP_H);
        };

        // The battery under the radio: click to take it out or put in the fullest spare (common's
        // onBattery)
        class BatteryButton: EGVAR(common,Knob) {
            idc = IDC_BATTERY;
            x = QUOTE(FRONT_X + GUI_BATTERY_VISIBLE_X * FRONT_W);
            y = QUOTE(FRONT_Y + GUI_BATTERY_VISIBLE_Y * FRONT_H);
            w = QUOTE(GUI_BATTERY_VISIBLE_W * FRONT_W);
            h = QUOTE(GUI_BATTERY_VISIBLE_H * FRONT_H);
            onMouseButtonUp = QUOTE(_this call EFUNC(common,onBattery));
        };
        // Volume
        class VolumeKnob: EGVAR(common,Knob) {
            idc = IDC_VOLUME;
            x = QUOTE(FRONT_X + GUI_VOLUME_X * FRONT_W);
            y = QUOTE(FRONT_Y + GUI_VOLUME_Y * FRONT_H);
            w = QUOTE(GUI_VOLUME_W * FRONT_W);
            h = QUOTE(GUI_VOLUME_H * FRONT_H);
            onMouseButtonUp = QUOTE([ARR_2('volume',_this select 1)] call EFUNC(common,onKnob));
        };
        // Off, low power, high power
        class PowerKnob: EGVAR(common,Knob) {
            idc = IDC_POWER;
            x = QUOTE(FRONT_X + GUI_POWER_X * FRONT_W);
            y = QUOTE(FRONT_Y + GUI_POWER_Y * FRONT_H);
            w = QUOTE(GUI_POWER_W * FRONT_W);
            h = QUOTE(GUI_POWER_H * FRONT_H);
            onMouseButtonUp = QUOTE([ARR_2('power',_this select 1)] call EFUNC(common,onKnob));
        };
        // The audio socket: headset or the built-in loudspeaker
        class AudioSocket: EGVAR(common,Knob) {
            idc = IDC_AUDIO;
            x = QUOTE(TOP_X + GUI_TOP_AUDIO_X * TOP_W);
            y = QUOTE(TOP_Y + GUI_TOP_AUDIO_Y * TOP_H);
            w = QUOTE(GUI_TOP_AUDIO_W * TOP_W);
            h = QUOTE(GUI_TOP_AUDIO_H * TOP_H);
            onMouseButtonUp = QUOTE([ARR_2('audio',_this select 1)] call EFUNC(common,onKnob));
        };
        // 00, 25, 50, 75 kHz
        class KhzKnob: EGVAR(common,Knob) {
            idc = IDC_KHZ;
            x = QUOTE(TOP_X + GUI_TOP_KHZ_X * TOP_W);
            y = QUOTE(TOP_Y + GUI_TOP_KHZ_Y * TOP_H);
            w = QUOTE(GUI_TOP_KHZ_W * TOP_W);
            h = QUOTE(GUI_TOP_KHZ_H * TOP_H);
            onMouseButtonUp = QUOTE([ARR_2('khz',_this select 1)] call EFUNC(common,onKnob));
        };
        // 0-9, 100 kHz steps
        class Khz100Knob: EGVAR(common,Knob) {
            idc = IDC_KHZ100;
            x = QUOTE(TOP_X + GUI_TOP_KHZ100_X * TOP_W);
            y = QUOTE(TOP_Y + GUI_TOP_KHZ100_Y * TOP_H);
            w = QUOTE(GUI_TOP_KHZ100_W * TOP_W);
            h = QUOTE(GUI_TOP_KHZ100_H * TOP_H);
            onMouseButtonUp = QUOTE([ARR_2('khz100',_this select 1)] call EFUNC(common,onKnob));
        };
        // 41-50 MHz
        class MhzKnob: EGVAR(common,Knob) {
            idc = IDC_MHZ;
            x = QUOTE(TOP_X + GUI_TOP_MHZ_X * TOP_W);
            y = QUOTE(TOP_Y + GUI_TOP_MHZ_Y * TOP_H);
            w = QUOTE(GUI_TOP_MHZ_W * TOP_W);
            h = QUOTE(GUI_TOP_MHZ_H * TOP_H);
            onMouseButtonUp = QUOTE([ARR_2('mhz',_this select 1)] call EFUNC(common,onKnob));
        };
    };
};

#undef FRONT_H
#undef FRONT_W
#undef FRONT_X
#undef FRONT_Y
#undef TOP_H
#undef TOP_W
#undef TOP_X
#undef TOP_Y
