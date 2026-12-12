# Source assets

Blender sources for the radios and their batteries. These files are not packed into the mod; `tools/build_models.py` builds the P3Ds, PAAs and rvmats in `addons/<component>/data/` from them (see the script's docstring and M3TR Radio Suite's `assets/README.md`, whose pipeline this is).

## Credits

The radio models come from Sketchfab and must be credited wherever the mod is published.

| Model | Original | Author | Licence |
| --- | --- | --- | --- |
| ER-315 | [ER-315 Military Radio (Game Ready)](https://sketchfab.com/3d-models/er-315-military-radio-game-ready-807a22ef39e44a80b434a69dc443f680) | Liam3D | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| TRC 532-4 | [Game-Ready Military Radio](https://sketchfab.com/3d-models/game-ready-military-radio-b605b158c78b4976862e7bbccdea27eb) | Maxitaxx | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

The ER-315's battery model (`radio_battery.blend`) was made for this mod.

## Layout

```text
assets/
  textures/   textures from the downloads, unchanged (glTF baseColor, metallicRoughness,
              normal, emissive, specularf0), prefixed with the radio (er315_, trc532_)
  entities/   one .blend per entity; materials link ../textures relatively, nothing is packed
```

Both folders are stored with Git LFS (`git lfs install` before cloning).

## Conventions

- Real-world scale in metres, object scale applied.
- Origin at the bottom centre of the body, resting on Z = 0.
- Front faces **+Y**, as in M3TR, Russian and Civilian Radio Suite.
- Each entity file has one collection named `er315_<entity>`, holding an empty `er315_<entity>` that all parts are parented to.
- Materials have backface culling on, so Blender's viewport shows faces the way Arma draws them.

## Entities

| File | What it is | Parts | Faces | Size W×D×H (m) |
| --- | --- | --- | --- | --- |
| `er315.blend` | ER-315 manpack, front panel facing +Y | 5 (+3 helpers) | 3,596 | 0.251 × 0.300 × 0.122 |
| `radio_battery.blend` | stand-in battery box | 2 | small | 0.112 × 0.061 × 0.127 |
| `trc532.blend` | TRC 532-4 handheld with whip and battery box | 9 | 10,400 | 0.095 × 0.056 × 0.644 |

### ER-315

Imported through MCP for Blender's Sketchfab integration (glTF), turned so the front panel faces +Y and the bottom rests on Z = 0, and scaled to the real radio's size (about 25 × 30 × 12 cm). One material, `er315` (baseColor, metallicRoughness, normal, 4096²). The panel (SINCGARS-like) has a 4 × 5 keypad, a one-line LCD, four knobs and the connectors A, B, C, F0-F2 and K (24 V).

| Part | What it is |
| --- | --- |
| `body` | housing, panel, keypad, display and connectors |
| `knob_channel`, `knob_mode`, `knob_volume`, `knob_squelch` | knobs G (channel 0-6, HLD), F (0 / RX / PWR), E (volume) and D (0 / SQ / 150Hz), cut out of the body so the radio window can turn them |
| `keypad` | helper: 20 quads just in front of the keys, rows MODE 1 2 3 ☼ / AUTH 4 5 6 ALRT / SERV 7 8 9 HLC / MENU ▲ 0 → ENTR; the build takes the key regions from its loose parts |
| `display`, `power_socket` | helpers: quads over the LCD (blanked, the window draws its own) and the K socket (the window's battery button) |

The helpers are only used by the `gui` step and have a `UVMap` layer: joined with the body without one, they would break the body's UVs.

`radio_battery.blend` is a plain beveled box (materials `er315_battery` and `er315_battery_contacts`, plain colours) for the battery item: the download has no battery.

### TRC 532-4

Imported through MCP for Blender's Sketchfab integration (glTF), turned so the front faces +Y and scaled to the real radio's width (95 mm). One material, `trc532` (baseColor, metallicRoughness, normal, 4096²). The download is one mesh; its loose parts were sorted into objects.

| Part | What it is |
| --- | --- |
| `body` | both housing halves, speaker and microphone, PTT keys, belt clip, screws |
| `knob_khz`, `knob_100khz`, `knob_mhz` | the frequency knobs on top with their screws, from left to right as seen with the front towards you |
| `knob_volume`, `knob_power` | the knobs at the bottom of the front |
| `audio_socket`, `antenna` | the connector and the whip with its socket, on top behind the knobs |
| `battery` | battery box, made for this mod: the download has none, and its body is 41 mm shorter than the real radio with battery. A 41 mm slice of the housing turned upside down, with closed ends |

The entity rests on the battery box, so the body starts at Z = 0.041. P3D only takes triangles and quads: a face with more corners makes the exporter leave out the whole LOD without an error.

## Docs pictures

`python tools/build_docs_pictures.py [radio ...]` draws the labelled radio windows for the docs into `docs/images/<radio>_controls.png` and `<radio>_controls_dark.png` (transparent, in the colours of the docs' light and dark theme; the pages show one each with `#only-light` / `#only-dark`): the window picture with its knob pictures and the LCD's home screen in Arma's `LCD14` font (unpacked from the game's `uifonts_f_data.pbo`; set `ARMA3` to the game folder), with a blue heading, a short text and a line to each control. The lines' ends come from the generated `gui_layout.hpp`; the labels and where their lines turn are set by hand in the script's `RADIOS`. Re-run it after the `gui` step of `build_models.py`. Copied from M3TR Radio Suite.
