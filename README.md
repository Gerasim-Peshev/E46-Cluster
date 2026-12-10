# E46 Cluster

Digital instrument cluster for a BMW E46 328Ci (1999). Stage 1: the app plus a desktop simulator.

## Get the code

Download it from GitHub (green **Code** button → **Download ZIP**, then unzip), or `git clone` the repository.

## Run without building

Every push to GitHub builds ready-to-run packages. Open the repository on GitHub (you must be signed in) → **Actions** → the latest green run → **Artifacts** at the bottom. Artifacts are kept for 90 days.

- **Windows 11:** download `cluster-windows-x64`, unzip it, open the `bin` folder and start `cluster.exe`. Keep the folder together; the `bin`, `plugins` and `qml` folders belong to each other.
- **macOS:** download `cluster-macos-arm64`. GitHub wraps it in a second zip, so unzip twice until you see `cluster.app`. The app is not signed by Apple, so macOS blocks downloaded copies. Open **Terminal**, type `xattr -cr ` (with the space), drag `cluster.app` into the Terminal window and press Enter. Then open the app normally. If macOS still refuses, go to **System Settings → Privacy & Security**, scroll down and click **Open Anyway**.

## Build and run on macOS (Apple Silicon, e.g. M2)

Install [Homebrew](https://brew.sh) if you don't have it, then in Terminal, inside the project folder:

```sh
brew install qt cmake ninja
cmake --preset release
cmake --build --preset release
open build/release/app/cluster.app
```

## Build and run on Windows 11 (x64)

1. Install **Visual Studio 2022 Build Tools** with the "Desktop development with C++" workload.
2. Install **Qt 6.8 LTS** with the Qt online installer: component "MSVC 2022 64-bit", and under "Developer and Designer Tools" tick **CMake** and **Ninja**.
3. Open **"x64 Native Tools Command Prompt for VS 2022"**, go to the project folder and run (change `6.8.3` to the Qt version you installed):

```bat
set QTDIR=C:\Qt\6.8.3\msvc2022_64
set PATH=%QTDIR%\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;%PATH%
cmake --preset release -DCMAKE_PREFIX_PATH=%QTDIR%
cmake --build --preset release
cmake --install build\release --prefix dist
dist\bin\cluster.exe
```

The install step copies the Qt files next to the program, so `dist` also runs on a computer without Qt. Run the `set` lines again whenever you open a new prompt.

## Run the tests

macOS:

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

Windows (after the two `set` lines above, so Qt's DLLs are found):

```bat
cmake --preset dev -DCMAKE_PREFIX_PATH=%QTDIR%
cmake --build --preset dev
ctest --preset dev
```

## Simulator controls

| Key | Steering-wheel button |
|---|---|
| R | R/T |
| V | Voice |

Hold a key for 0.6 s for a long press.

## Simulator panel

A second window opens next to the cluster. Drag the sliders to set speed, rpm, coolant, fuel, outside temperature and consumption, tick boxes to light the warning lamps, or switch on **Demo drive** to watch a repeating drive through all five gears. Touching any control stops the demo. Start with `--no-sim` to hide the panel.

Other options: `--themes <folder>` loads themes from another folder (or set `CLUSTER_THEMES_DIR`), `--fullscreen` opens the cluster full screen.
