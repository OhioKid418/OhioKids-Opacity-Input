# Opacity Input — Android arm64 source project

This project targets Geometry Dash **2.2091 Android** and is intended for a 64-bit Geode build.

## What it changes
Adds a numeric field beside the color picker's opacity slider. Enter values such as `0.50` instead of dragging the slider. Typing a valid value from `0.00` through `1.00` updates the popup's opacity, label, preview state, and slider. Dragging the slider updates the text field.

## Important build status
This is an **implementation source project**, not a compiled `.geode` package. It has not been compiled against your exact installed Geode SDK, so it must be built and tested before installation. Geode's Android build requires its SDK binaries and Android NDK; the official instructions use `geode build -p android64`.

## Build on a computer
1. Install the Geode SDK/CLI and Android NDK.
2. In this project folder, install Android 64-bit SDK binaries:
   `geode sdk install-binaries -p android64`
3. Build:
   `geode build -p android64`
4. Copy the resulting `.geode` from `build-android64` to:
   `/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`
5. Launch Geometry Dash through Geode.

## References
- Geode Android build guide: https://github.com/geode-sdk/docs/blob/main/getting-started/create-mod.md
- Geode modify/delegate tutorial: https://github.com/geode-sdk/docs/blob/main/tutorials/modify.md
- GD 2.2091 ColorSelectPopup behavior: https://gd.tcbot.pro/2.2091/win/GeometryDash.exe/broma/fn/ColorSelectPopup%3A%3Ainit
- Opacity update method: https://gd.tcbot.pro/2.2091/win/GeometryDash.exe/broma/fn/ColorSelectPopup%3A%3AupdateOpacity
