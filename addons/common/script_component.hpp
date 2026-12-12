#define COMPONENT common
#define COMPONENT_BEAUTIFIED Common
#include "\z\er315\addons\main\script_mod.hpp"
#include "\z\er315\addons\main\script_macros.hpp"
#include "script_radio.hpp"

// Channel plan: CHANNEL_COUNT VHF FM channels per preset (0-6, the channel knob's positions),
// 0.5 MHz apart, the four presets 8 MHz apart (default 40.000-43.000, default2 48.000-51.000 and
// so on). It is M3TR Radio Suite's plan, so channel n is the M3TR's channel n + 1 of the same
// preset and the radios talk out of the box (without depending on each other).
#define CHANNEL_COUNT 7
#define PRESET_BASE_FREQUENCY 40
#define PRESET_SPACING 8
#define CHANNEL_SPACING 0.5
// Frequencies the FREQ page accepts (MHz), and the tone the squelch knob's 150Hz position sets
#define MIN_FREQUENCY 30
#define MAX_FREQUENCY 87.975
#define SQUELCH_TONE 150
// Frequency knobs (onKnob) work in steps of 25 kHz: 40 to the MHz
#define FREQUENCY_STEPS 40
// Characters of a channel name the radio's display shows (CHAN page); ACRE2's hints show it all
#define CHANNEL_NAME_LENGTH 6

// Battery charge (0-1) below which the battery on the LCD blinks
#define BATTERY_LOW 0.1

// How often (seconds) a player's radios are checked for an empty battery, for the hint
#define BATTERY_CHECK_INTERVAL 10

// How often (seconds) the open radio dialog's LCD is updated
#define LCD_REFRESH_INTERVAL 0.25

// Switching a radio on (startBoot), timed like ACRE2's AN/PRC-152: its on/off state while it boots
// (ACRE2 only uses radios whose state is 1) and how long that takes (seconds), with the logo on
// the LCD. After that the radio works, but the LCD shows a progress bar and the keys do nothing
// until BOOT_SCREEN_TIME (seconds from switching on).
#define RADIO_BOOTING 0.5
#define BOOT_TIME 3
#define BOOT_SCREEN_TIME 8.25

// Battery swap animation in the radio dialog (changeBattery): seconds per slide off or on, and
// the pause without battery between them
#define BATTERY_SLIDE_TIME 0.6
#define BATTERY_SWAP_PAUSE 0.3

// Volume knob step; five steps from off to full
#define VOLUME_STEP 0.2
