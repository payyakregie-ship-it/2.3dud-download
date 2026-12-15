# URCLAIM Editor Icon Settings

A Geometry Dash Geode mod project intended to provide only the custom icon-settings interface requested for the editor:

- Icon type selector (Cube, Ship, Ball, UFO, Wave, Robot, Spider, Swing)
- Icon picker grid
- Primary and secondary color selection
- Glow toggle
- OK button

## Target

- Geometry Dash: 2.2081 (intended target; runtime compatibility is not yet verified)
- Geode: 5.11.2 (build SDK target)
- Android: 32-bit / armeabi-v7a

## Build

Open the **Actions** tab and run **Build URCLAIM Icon Settings (Android 32-bit)**, or push a commit to `main`. The workflow uploads a `.geode` artifact if compilation succeeds.

## Current status

This repository currently contains an initial Geode project scaffold and Android 32-bit build workflow. The custom icon-settings popup is **not implemented yet**, and no working `.geode` file is included. A successful Actions build only confirms the scaffold compiles; the finished interface still needs implementation and in-game testing.
