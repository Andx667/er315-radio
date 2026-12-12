// Shared by the radio addons (config) and the common functions.

// ACRE2 component connector types (CfgAcreComponents connectors[]), as ACRE2 numbers them
#define CONNECTOR_SMA 6
#define CONNECTOR_U_283 3
#define CONNECTOR_BNC 2
// Connector between the radio and its vehicle rack: our own type, so only ER-315 racks take it
// (M3TR Radio Suite uses 100, Russian Radio Suite 101)
#define CONNECTOR_ER315_RACK 102
// Connector indexes: the rack's radio connector (connectors[] entry 1) and the radio's vehicle
// connector (entry 2)
#define RACK_CONNECTOR_RADIO 1
#define RADIO_CONNECTOR_RACK 2

// Every radio dialog uses the same IDD and IDCs, so one set of functions drives them all.

// Not 17300, the IDD M3TR, Russian and Civilian Radio Suite share
#define IDD_RADIO 17315
#define IDC_CHANNEL 201
#define IDC_VOLUME 202
// Mode switch, OFF / RX / PWR (onKnob "power"), and squelch knob, 0 / SQ / 150Hz (onKnob "squelch")
#define IDC_POWER 203
#define IDC_SQUELCH 206
// Frequency knobs of a radio without channels (onKnob "mhz", "khz100", "khz"), and its audio
// socket, which switches between headset and loudspeaker (onKnob "audio")
#define IDC_MHZ 207
#define IDC_KHZ100 208
#define IDC_KHZ 209
#define IDC_AUDIO 210
// Knob pictures, drawn under the knob buttons above
#define IDC_CHANNEL_PICTURE 301
#define IDC_VOLUME_PICTURE 302
#define IDC_POWER_PICTURE 303
#define IDC_SQUELCH_PICTURE 306
#define IDC_MHZ_PICTURE 307
#define IDC_KHZ100_PICTURE 308
#define IDC_KHZ_PICTURE 309
// Invisible button over the keypad that finds the clicked key (er315_keys[] of the dialog), and
// the shade that briefly darkens a pressed key
#define IDC_KEYS 204
#define IDC_KEY_PRESSED 304
// Battery picture (from M3TR, for a battery that shows in the window): its frames slide the battery off when it is swapped (changeBattery)
#define IDC_BATTERY_PICTURE 305
// Invisible button over the battery (onBattery): take it out, or put one in
#define IDC_BATTERY 205

// LCD controls are placed in fractions of the display region. A dialog defines LCD_BOX_X/Y/W/H
// (its picture box) and LCD_DISPLAY_X/Y/W/H (the display region from its gui_layout.hpp) and
// then places each control with LCD_POS(x, y, w, h); the text fills the control's height.
#define LCD_POS(fx,fy,fw,fh) \
    x = QUOTE(LCD_BOX_X + (LCD_DISPLAY_X + fx * LCD_DISPLAY_W) * LCD_BOX_W); \
    y = QUOTE(LCD_BOX_Y + (LCD_DISPLAY_Y + fy * LCD_DISPLAY_H) * LCD_BOX_H); \
    w = QUOTE(fw * LCD_DISPLAY_W * LCD_BOX_W); \
    h = QUOTE(fh * LCD_DISPLAY_H * LCD_BOX_H); \
    sizeEx = QUOTE(fh * LCD_DISPLAY_H * LCD_BOX_H)

// The radio picture is twice as wide as high: as large as fits 85 % of the screen height and 95 %
// of its width, centred. pixelW / pixelH keeps its shape on every aspect ratio. Regions from the
// radio's gui_layout.hpp are fractions of it.
#define BOX_H ((0.85 * safeZoneH) min (0.95 * safeZoneW * pixelH / pixelW / 2))
#define BOX_W (BOX_H * 2 * pixelW / pixelH)
#define BOX_X (0.5 - BOX_W / 2)
#define BOX_Y (0.5 - BOX_H / 2)
