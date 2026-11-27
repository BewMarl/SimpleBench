# SimpleBench

SimpleBench is an early-stage desktop workbench for hardware development and debugging. The goal is to bring instrument controls, serial and RF telemetry, plots, and packet inspection into one app.

## Build

From the repository root, configure and build with CMake:

```powershell
cmake -S . -B build
cmake --build build --target clean
cmake --build build --config Debug --target SimpleBench
```

If SDL2 is not installed, CMake downloads the pinned SDL2 version during configuration. Git and an internet connection are needed for that first setup. The default VS Code build task runs the configure, clean, and build steps for you.

## Code layout

- `Src/ui/ui.c` owns the screen state and drawing decisions. It uses the window interface, not SDL.
- `Drivers/src/window.c` owns SDL window creation, input translation, event polling, and canvas drawing.
- `Drivers/inc/window.h` is the interface between those layers.

The starting screen handlers currently clear the canvas. Add each screen's drawing calls to the matching `ui_draw()` case. From the main menu, press `1` for the power-supply screen or `2` for settings; press `Escape` to return to the main menu.
