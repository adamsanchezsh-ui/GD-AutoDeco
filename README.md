# AutoDeco

High quality automatic decoration mod for Geometry Dash.

**Version 1.1.0** – ready for Geode

## Features

- Beautiful preset templates
- **Locked In Gluttony** hell theme (Gate → Hell)
- Select All button
- Change background independently
- Good color separation (spikes / blocks / accents)
- Clean Geode structure

## Templates

| Template              | Description                              |
|-----------------------|------------------------------------------|
| Modern Clean          | Soft modern blue look                    |
| Classic 1.9           | Nostalgic old GD                         |
| Neon Glow             | Strong neon                              |
| Minimal Dark          | Very dark minimal                        |
| Atmospheric           | Moody purple                             |
| **Locked In Gluttony**| Main hell theme – blood & fire           |
| Infernal              | Even darker hell                         |
| Frozen Hell           | Cold + blood hybrid                      |

## How to install

### Option A – From source (recommended while developing)

1. Install [Geode](https://geode-sdk.org)
2. Clone this repo
3. Set `GEODE_SDK` environment variable
4. Build:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

5. The `.geode` file will appear in the build folder → put it into your Geometry Dash mods folder.

### Option B – Release

When a release is published, just download the `.geode` file and drop it into the mods folder.

## Usage

1. Open Level Editor
2. Click **AutoDeco** button
3. Choose template → **Apply Template**
4. Or use **BG < >** + **Apply BG Only** to change only background
5. Use **Select All** button anytime

## Credits

Made for the level **Locked In Gluttony** and the GD community.
