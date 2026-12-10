# Dongle Demo simulator

This host program compiles the same `DemoState.cpp` and `DemoView.cpp` used by the Arduino sketch. The minimal `fake/TFT_eSPI.h` implements the drawing operations required by that renderer. It uses the original TFT_eSPI 2.5.43 Font 1 and Font 2 glyph tables, without relying on system fonts.

It simulates a BOOT press at two, four, and six seconds. The output is a four-times nearest-neighbor enlargement of the 160 × 80 screen, surrounded by a neutral bezel. The bezel is a preview frame, not a model or photograph of the dongle.

## Build and regenerate

Requirements: CMake 3.20+, a C++17 compiler, and ImageMagick's `magick` command. The Windows path has been tested with Visual Studio 2022 / MSVC 19.44. Unix commands are provided for CMake-compatible host toolchains but have not been tested on Linux or macOS.

From the repository root, run:

```powershell
./tools/simulator/make_images.ps1
```

Or, from a Unix shell:

```sh
sh tools/simulator/make_images.sh
```

Both scripts generate these files in `docs/images/`:

- `demo.gif`: 8 seconds, 200 frames, 25 FPS, 736 × 416 pixels.
- `cyan.png`, `green.png`, `orange.png`, `magenta.png`: one snapshot of each accent color.

An optional first argument selects a different output directory.

## Manual build

```sh
cmake -S tools/simulator -B tools/simulator/build
cmake --build tools/simulator/build --config Release
```

On Windows with the Visual Studio generator:

```powershell
./tools/simulator/build/Release/dongle_demo_sim.exe docs/images
```

On Unix with a single-configuration generator:

```sh
./tools/simulator/build/dongle_demo_sim docs/images
```

The executable writes the GIF directly and exports four PPM snapshots. Convert each snapshot with `magick docs/images/cyan.ppm -strip docs/images/cyan.png`, replacing the color name as needed. The wrapper scripts perform this conversion and remove their PPM intermediates. Metadata is stripped so regeneration is deterministic.

## Scope and licenses

The animation and drawing calls are shared with the device. SPI, DMA, GPIO, USB, and the panel's electrical behavior are not emulated. Host raster primitives approximate TFT_eSPI's primitives; the preview is not a pixel-comparison test against captured hardware output.

`GifWriter.h` comes from Luis Llamas's [ESP32-BrickBreaker](https://github.com/luisllamasbinaburo/ESP32-BrickBreaker), under AGPL-3.0. This host simulator is distributed under AGPL-3.0-only. The shared demo source remains Apache-2.0, and copied font data keeps its Bodmer / Adafruit notices. See [NOTICE](../../NOTICE), [AGPL-3.0](../../LICENSES/AGPL-3.0.txt), and [TFT_eSPI notices](../../LICENSES/TFT-eSPI.txt).
