# AutoDeco for Geometry Dash

**Automatic level decoration mod** with templates, backgrounds, spikes and more.

Built with [Geode](https://geode-sdk.org/).

## Features

- **Menu with template selection**
- Automatic background + ground replacement
- Smart spike coloring (many spike IDs supported)
- Block recoloring
- Special **Hell / Gluttony** theme support
- Easy to expand with your own templates

## Templates

| Template              | Style                              |
|-----------------------|------------------------------------|
| Modern Clean          | Clean modern look                  |
| Classic 1.9           | Old school GD                      |
| Neon Glow             | Bright neon colors                 |
| Minimal Dark          | Dark & minimal                     |
| Atmospheric           | Moody atmosphere                   |
| **Locked In Gluttony**| Hell theme – Gate → entrance to Hell. Blood red spikes, crimson blocks, fire accents |

### Locked In Gluttony
Specially made for the level **"Locked In Gluttony"**.
- Dark hellish background
- Blood-red spikes
- Dark crimson blocks
- Fire/lava accent colors
- Designed around the concept: **Gate at the beginning → descent into Hell**

## Installation

1. Install [Geode](https://geode-sdk.org/install)
2. Download the latest release from [Releases](https://github.com/adamsanchezsh-ui/GD-AutoDeco/releases)
3. Put the `.geode` file into your mods folder

## Building

```bash
# Make sure GEODE_SDK is set
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## How to use

1. Open the level editor
2. Click the **AutoDeco** button
3. Select a template (especially **Locked In Gluttony**)
4. Click **Apply Deco**

## Credits

- Made with Geode
- Created for the GD community
- Special template for *Locked In Gluttony*
