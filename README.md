# 🎨 Color Opacity Input

A **Geometry Dash mod** for [Geode](https://geode-sdk.org/) that lets you enter exact opacity values instead of fighting with the slider.

Want `0.50` opacity? Just type it. No more trying to land on the perfect pixel 😭

## ✨ Features

- 🎯 **Precise opacity input** — Enter exact decimal values like `0.50`.
- 💯 **Percentage mode** — Use values from `0` to `100` instead.
- 🔄 **Live synchronization** — The input and opacity slider automatically stay in sync.
- 📐 **Custom positioning** — Adjust the input's X and Y offsets.
- 🎮 **Native Geometry Dash UI** — Designed to fit into supported color-selection popups.
- 📦 **Multi-platform builds** — Build targets for Windows, macOS, Android, and iOS.

## ⚙️ Settings

Customize the mod through the Geode mod settings menu.

| Setting | Description |
|---|---|
| 💯 **Use Percent** | Switch between decimal opacity (`0.00–1.00`) and percentage (`0–100`) input. |
| ↔️ **Input X Offset** | Move the input horizontally. |
| ↕️ **Input Y Offset** | Move the input vertically. |

### 📝 Input examples

| Mode | Example | Meaning |
|---|---:|---|
| Decimal | `0.50` | 50% opacity |
| Decimal | `0.25` | 25% opacity |
| Percent | `50` | 50% opacity |
| Percent | `100` | Fully opaque |

## 📥 Installation

1. Open the repository's **Actions** tab.
2. Select the latest successful build.
3. Download the **Build Output** artifact.
4. Extract the downloaded ZIP file.
5. Locate the `.geode` package inside.
6. Install it through Geode.

> ⚠️ The downloaded Actions artifact is a ZIP containing the actual `.geode` package. Don't rename the outer ZIP.

## 🛠️ Building

Want to build the mod yourself?

### Requirements
- [Geode SDK](https://docs.geode-sdk.org/)
- [Geode CLI](https://docs.geode-sdk.org/getting-started/)
- CMake
- A compatible C++ compiler

### Build command

```bash
geode build
