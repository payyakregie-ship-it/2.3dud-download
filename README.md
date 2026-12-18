# 2.3 Loader

A Geode mod hub for Geometry Dash 2.2081 (Android32 and Android64).

## Current implementation status

This branch currently contains:
- 2.3 Loader Geode metadata and build configuration.
- A nine-entry built-in catalog.
- A menu entry and Mod Store panel.
- Saved ON/OFF preferences for catalog entries.

The ON/OFF preferences currently store user selections only. They do not activate the gameplay/editor features listed in the catalog yet.

## Planned catalog

1. Icon Trigger — actual icon artwork object creation and trigger integration.
2. 2.1 Ship Physics — verified 2.1/2.2 physics profile switching.
3. Frame Perfect Counter — input capture, frame timing and safe playback/inspection.
4. Collab 2.3 — collaboration and level-section exchange.
5. Mods Box — installed-mod dashboard.
6. Easy 3D — editor depth/perspective tools.
7. Time — editor timeline tools.
8. Fake Mod — UI mockup tools only.
9. Add Mods — validated package import and installation.

## Package security

Downloaded packages must be integrity-checked and must be native Geode packages built for a compatible game version and architecture. This loader does not execute downloaded scripts or arbitrary code. No package download endpoints are configured yet, so the store must not advertise any catalog item as downloadable until its package has been published and verified.

## Build

GitHub Actions builds Android32 and Android64 against Geometry Dash 2.2081 using Geode SDK 5.11.2.
