# AutoDeco for Geometry Dash

**Automatic level decoration mod** with templates, backgrounds, spikes and more.

Built with [Geode](https://geode-sdk.org/).

## Features

- **Menu with template selection**
- Automatic background replacement
- Smart spike adjustment / replacement
- Multiple styles:
  - Modern Clean
  - Classic 1.9
  - Neon Glow
  - Minimal Dark
  - Atmospheric
- Easy to expand with your own templates

## Installation

1. Install [Geode](https://geode-sdk.org/install)
2. Download the latest release from [Releases](https://github.com/adamsanchezsh-ui/GD-AutoDeco/releases)
3. Put the `.geode` file into your mods folder

## Building

```bash
geode new
# or manually:
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## How to use

1. Open the level editor
2. Press the AutoDeco button (or open the menu)
3. Select a template
4. Click **Apply Deco**

## Templates

| Template       | Style              |
|----------------|--------------------|
| Modern Clean   | Clean modern look  |
| Classic 1.9    | Old school GD      |
| Neon Glow      | Bright neon colors |
| Minimal Dark   | Dark & minimal     |
| Atmospheric    | Moody atmosphere   |

## Credits

- Made with Geode
- Created for the GD community
