# er315_main

The mod's base addon: every other addon requires it. It has no functions or settings of its own.

## How it works

- `config.cpp`: the `CfgPatches` entry the other addons list in `requiredAddons[]`, needing CBA and ACRE2.
- `script_mod.hpp`: prefix (`er315`), mod name, author and the minimum Arma version.
- `script_version.hpp`: the version (`MAJOR.MINOR.PATCH`), bumped only for releases.
- `script_macros.hpp`: CBA's common macros plus `PREP`, included by every component's `script_component.hpp`.
- `script_radio_ids.hpp`: `ER315_RADIO_IDS(base)` declares the 512 `<base>_ID_<n>` item classes ACRE2 gives each radio in play. The base classname must start with `ACRE`, or ACRE2 ignores the item.
