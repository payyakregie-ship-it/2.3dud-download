# URCLAIM Editor Icon Settings

A focused Geometry Dash Geode project for the requested custom player-icon artwork concept.

## Build matrix

GitHub Actions is configured to attempt these four combinations:

| Geometry Dash | Android ABI |
|---|---|
| 2.2081 | 32-bit (ARMv7) |
| 2.2081 | 64-bit (ARM64) |
| 2.2091 | 32-bit (ARMv7) |
| 2.2091 | 64-bit (ARM64) |

Each combination is uploaded as a separate Actions artifact. Open **Actions**, select the latest workflow run, and download the artifact whose name matches your Geometry Dash version and Android architecture.

## Important status

These are build targets, not proof of compatibility. The 2.2091 jobs may fail if matching Geode SDK bindings are unavailable. The project source is still an initial scaffold: the requested artwork/trigger implementation is not complete, and a successful compile would not by itself prove that the feature works in-game or that a published level is vanilla-compatible.

The workflow changes the Android GD version in a temporary copy of `mod.json` for each matrix job; the repository's default `mod.json` remains set to 2.2081.
