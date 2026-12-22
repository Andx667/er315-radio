# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

<!-- TEMPLATE: `hemtt publish` looks up the entry whose heading exactly
matches the current project version (see .hemtt/project.toml's
[version] / addons/main/script_version.hpp) -- so before publishing,
rename "[Unreleased]" below to "[X.Y.Z] - YYYY-MM-DD" matching that
version, and start a fresh empty [Unreleased] section above it. -->

## [Unreleased]

## [1.1.1] - 2026-12-22

### Fixed

* Common - Fix batteries in multiplayer: other players hear a radio right after a battery swap or mounting instead of up to 5 s later, the battery button works under Zeus remote control, and a shared manpack's battery can no longer come back after its holder took it out (#12) by Andx

## [1.1.0] - 2026-12-12

### Added

* TRC532 - Add the TRC 532-4, a French VHF handheld tuned with frequency knobs, with its battery (#9) by Andx

## [1.0.1] - 2026-12-07

### Fixed

* Common - Fix the vehicle rack not having the vehicle antenna: ACRE2 never attached it, so a mounted radio used its own whip (#5) by Andx

## [1.0.0] - 2026-12-05

### Added

* Radio - Add the ER-315 as an ACRE2 manpack radio, with a radio window, menus, receive-only mode, squelch tone and optional batteries by Andx
* Radio - Add the ER-315 vehicle rack (50 W, vehicle power, battery charging) by Andx
