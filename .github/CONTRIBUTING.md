# Contributing Setup & Guidelines

## Setting up the Development Environment

### 1. Clone the repository from GitHub

### 2. Install HEMTT

The latest version of HEMTT can be installed by running:

```cmd
winget install hemtt
```

## Coding Guidelines

This mod follows the same coding guidelines as the ACE3 mod, which can be found [here](https://ace3.acemod.org/wiki/development/coding-guidelines).

## Releasing

1. Bump `MAJOR`/`MINOR`/`PATCH` in `addons/main/script_version.hpp`.
2. In `CHANGELOG.md`, rename `## [Unreleased]` to `## [X.Y.Z] - YYYY-MM-DD` and start a new empty `## [Unreleased]` above it. `hemtt publish` needs the entry whose heading matches the version exactly.
3. Merge to `main`, then rename the draft release "Unreleased" and its tag to `vX.Y.Z`, write its notes from the changelog entry and publish it. The release workflow attaches the zip and the Discord notice goes out.
4. Run `hemtt publish` with Steam running and logged in: it uploads to the Workshop item in `meta.cpp` with `workshop/steam_description.md` and the changelog entry.
