# 3DS Stream — Skylanders Edition (starter)

A small native Nintendo 3DS homebrew **catalog prototype**. It is not Netflix and
does not include or unlock copyrighted Skylanders Academy episodes.

## What this starter does
- Runs as a native 3DS homebrew app.
- Shows a Skylanders Academy series page and a simple menu.
- Uses the D-pad / A / B / START.
- Can be built as a `.3dsx` using devkitPro.

## Important limitation
This first version is a catalog/UI prototype only. It does **not** stream video.
The New Nintendo 3DS does not provide a built-in Netflix-style streaming service,
and modern streaming sites use formats/DRM that this simple homebrew player cannot
play. A future version could open official, publicly available episode/trailer
pages in an external browser where supported, or play compatible videos supplied
by the user.

## Build locally
Install devkitPro with the 3DS development tools (`3ds-dev`), then run:

```sh
make
```

The output is `3ds-stream.3dsx`.

## Build a CIA
CIA packaging needs additional metadata and tools (including `makerom` and
`bannertool`). The easiest reliable route is to start from a maintained 3DS
homebrew build template and follow its CIA target instructions:
https://github.com/anpep/3DSBuildTemplate

This repository intentionally does not ship a fake/prebuilt CIA. The GitHub
workflow builds a `.3dsx` artifact; it does not claim to produce a CIA.

## Install
Copy `3ds-stream.3dsx` into `/3ds/` on the SD card and launch it with Homebrew
Launcher. Do not install random CIA files from unknown sources.
