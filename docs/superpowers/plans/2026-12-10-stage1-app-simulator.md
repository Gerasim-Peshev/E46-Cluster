# E46 Cluster — Stage 1: App + Desktop Simulator Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** A Qt 6 / QML cluster app that runs on macOS (M2) and Windows 11 (Ryzen 5) as a 1920×720 simulator: four themes, the steering-wheel menu (option A), the CarPlay-only mode with the bottom warning strip, settings, and a simulator panel feeding fake car data.

**Architecture:** C++ core (vehicle state, gear estimate, menu state machine, settings, theme registry, strings) exposed to QML. Themes are folders on disk (`theme.json` + QML), loaded at runtime with a `Loader`. In stage 1 the data source is a simulator panel and the steering-wheel buttons are keyboard keys; later stages swap in the ESP32 serial source and the real CarPlay view behind the same interfaces.

**Tech Stack:** C++17, Qt 6 (Core, Gui, Qml, Quick, QuickControls2, Test), CMake ≥ 3.21 + Ninja, Qt Test + CTest, GitHub Actions.

**Spec:** Claude Doc "Дигитален километраж за BMW E46 328Ci (1999)" — https://claude.ai/artifact/78bJdj9DksEKaCAD1ZgSVs (sections "Екранът", "Етапи и бюджет", "Какво остава").

## Global Constraints

- Must build and pass tests on: macOS 14+ arm64 (Homebrew Qt), Windows 11 x64 (Qt 6.8 LTS, MSVC 2022), Ubuntu 24.04 (Qt 6.4.2 — the dev workspace). **No Qt API newer than 6.4.**
- Logical screen is exactly **1920×720**. On desktop the root item is scaled to fit the window keeping aspect ratio; initial window 1440×540. `--fullscreen` flag opens fullscreen (used on the Pi later).
- Default language **English**; Bulgarian is the only other option. Default units **km/h, °C, l/100 km**.
- Steering-wheel controls (menu option A): R/T short = open menu / back (Root → close); R/T long = outside menu toggle CarPlay-only, inside menu close the whole menu; Voice short = next item (wraps); Voice long = activate item. Up/down arrows are never used.
- Simulator keys: **R** = R/T, **V** = Voice. Long press threshold **600 ms**, fires while still held. Keyboard auto-repeat events are ignored.
- Menu root items, in order: Themes, CarPlay only, Settings. Settings items, in order: Language, Speed unit, Temperature, Restart.
- The selected theme persists across restarts. "CarPlay only" is temporary: leaving it returns to the selected theme without changing it.
- CarPlay-only mode and the "carplay-only" theme: CarPlay fills the screen above a permanent black strip; current speed in the strip's centre (always visible; its look is up to the theme/strip, "000 km/h" was only a placeholder); warning lamps light on the strip only while active; no full-screen pop-ups.
- Theme folder = `theme.json` (`id`, `name`, `carplayZone` ∈ `none|full|center|right`, `entry`) + QML + images. Themes `import Cluster` for shared components and read data from context properties `vehicle`, `units`, `strings`, `night`.
- Gear: computed from rpm/speed (manual gearbox, no sensor); "–" (value 0) when it can't be determined. Defaults (to be verified in stage 2): ratios 4.21 / 2.49 / 1.66 / 1.24 / 1.00, final drive 2.93, tyre circumference 1.952 m, tolerance ±8 %, no estimate below 5 km/h or 700 rpm.
- CarPlay in stage 1 is a placeholder rectangle labelled with its zone size; no USB/dongle code.

## Review Focus

1. Saved theme id that no longer exists, or a theme folder with broken `theme.json`/QML → the app falls back to another theme (finally a built-in fallback) and never shows a black screen. (Tests in Task 6 and Task 9.)
2. Holding a key: OS auto-repeat sends repeated press/release pairs → must still be one long press, not many shorts. (Task 7.)
3. Gear at standstill, clutch in / neutral coasting, between gears, rpm 0 → "–", never a wrong gear or a division by zero. (Task 3.)
4. A string missing from `bg.json` → English text, never blank or a raw key unless English lacks it too. (Task 5.)
5. Menu and CarPlay-only interplay: R/T long while the menu is open closes the menu and does **not** toggle CarPlay-only; choosing a theme while CarPlay-only is active leaves CarPlay-only and shows that theme. (Tasks 8 and 9.)

---

## File Structure

```
CMakeLists.txt                 root: options, Qt find, subdirs, theme copy
CMakePresets.json              presets: dev (Ninja, Debug), release, ci
README.md                      build/run on macOS and Windows 11
.github/workflows/ci.yml       build + ctest on macos-14, windows-2022, ubuntu-24.04
app/
  CMakeLists.txt               cluster_core (static lib) + cluster (exe) + QML module "Cluster"
  main.cpp                     args, engine, context properties, windows
  core/VehicleState.{h,cpp}    all live car values as Q_PROPERTYs
  core/Units.{h,cpp}           unit enums + conversions + labels
  core/GearEstimator.{h,cpp}   pure gear estimate
  core/Settings.{h,cpp}        QSettings-backed persistent settings
  core/Strings.{h,cpp}         en/bg string tables with fallback
  core/ThemeRegistry.{h,cpp}   scan/validate theme folders, resolve saved id
  core/Buttons.h               enum Button, enum Press
  core/LongPressDetector.{h,cpp}
  core/MenuController.{h,cpp}  menu state machine
  core/AppController.{h,cpp}   current theme, CarPlay-only, wiring
  sim/KeyboardInput.{h,cpp}    key events -> Button/Press
  sim/SimulatorSource.{h,cpp}  manual values + deterministic demo drive
  i18n/en.json, i18n/bg.json   (resources)
qml/
  Main.qml                     scaled 1920x720 root, theme Loader, CarPlay-only screen, menu
  MenuOverlay.qml
  SimulatorPanel.qml           separate window (desktop only)
  FallbackTheme.qml            built-in last-resort theme
  components/CarPlayView.qml   placeholder (module Cluster)
  components/WarningStrip.qml  black strip: speed + active lamps (module Cluster)
  components/RoundGauge.qml    needle gauge (module Cluster)
  components/GearIndicator.qml (module Cluster)
themes/
  car-data/      theme.json, Theme.qml     carplayZone none
  carplay-only/  theme.json, Theme.qml     carplayZone full
  map-center/    theme.json, Theme.qml     carplayZone center
  rpm-center/    theme.json, Theme.qml     carplayZone right
tests/
  CMakeLists.txt
  tst_smoke.cpp tst_units.cpp tst_gear.cpp tst_settings.cpp tst_strings.cpp
  tst_themeregistry.cpp tst_longpress.cpp tst_menu.cpp tst_app.cpp tst_sim.cpp tst_qml.cpp
```

---

### Task 1: Project skeleton, presets, CI

**Files:**
- Create: `CMakeLists.txt`, `CMakePresets.json`, `app/CMakeLists.txt`, `app/main.cpp`, `qml/Main.qml`, `tests/CMakeLists.txt`, `tests/tst_smoke.cpp`, `.github/workflows/ci.yml`, `README.md`, `.gitignore`

**Interfaces:**
- Produces: CMake targets `cluster_core` (STATIC, links Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick), `cluster` (executable; on macOS `MACOSX_BUNDLE`, on Windows `WIN32_EXECUTABLE`), QML module URI `Cluster` version 1.0; helper `cluster_add_test(name)` in `tests/CMakeLists.txt` that builds `tests/<name>.cpp` against `cluster_core` + Qt6::Test and registers it with CTest with env `QT_QPA_PLATFORM=offscreen`. Build copies `themes/` to `<build>/themes` (and into `cluster.app/Contents/Resources/themes` on macOS).

- [ ] **Step 1: Write `tests/tst_smoke.cpp`** — one QTest slot `coreLinks()` that constructs a `QCoreApplication`-free check: `QVERIFY(QT_VERSION >= QT_VERSION_CHECK(6, 4, 0));`.
- [ ] **Step 2: Install Qt in the workspace** — `apt-get install -y qt6-base-dev qt6-declarative-dev qml6-module-qtquick qml6-module-qtquick-controls qml6-module-qtquick-window qml6-module-qtqml-workerscript qml6-module-qttest libgl-dev`. Expected: `qmake6 --version` prints 6.4.2.
- [ ] **Step 3: Write CMake files and presets.** Presets: `dev` (Ninja, Debug, `build/dev`), `release` (Ninja, Release, `build/release`), `ci` (inherits release, `CLUSTER_BUILD_TESTS=ON`). Option `CLUSTER_SIMULATOR` default ON. `main.cpp` opens `qml/Main.qml` showing a black 1920×720 item scaled into a 1440×540 window.
- [ ] **Step 4: Build and test.** Run: `cmake --preset dev -DCLUSTER_BUILD_TESTS=ON && cmake --build --preset dev && ctest --preset dev --output-on-failure`. Expected: `100% tests passed`.
- [ ] **Step 5: Write `ci.yml`.** Matrix: `macos-14` (arm64), `windows-2022` (MSVC x64, `ilammy/msvc-dev-cmd`), `ubuntu-24.04` (apt packages from Step 2). Qt via `jurplel/install-qt-action@v4`, version `6.8.*`, modules none extra. Steps: configure `--preset ci`, build, `ctest --preset ci`.
- [ ] **Step 6: Write `README.md`** — macOS: `brew install qt cmake ninja`, then the three commands from Step 4 with `--preset release`, run `build/release/app/cluster.app`. Windows 11: Qt online installer (Qt 6.8 LTS, "MSVC 2022 64-bit"), Visual Studio 2022 Build Tools (C++ workload), run from "x64 Native Tools Command Prompt" with `-DCMAKE_PREFIX_PATH=C:\Qt\6.8.x\msvc2022_64`, run `build\release\app\cluster.exe`. Keys: R, V; simulator window.
- [ ] **Step 7: Commit** — `git add -A && git commit -m "build: project skeleton, presets, CI"`

### Task 2: VehicleState and Units

**Files:**
- Create: `app/core/VehicleState.{h,cpp}`, `app/core/Units.{h,cpp}`
- Test: `tests/tst_units.cpp`

**Interfaces:**
- Produces:
  - `class VehicleState : QObject` with `Q_PROPERTY` (READ/WRITE/NOTIFY each): `double speedKmh`, `int rpm`, `double coolantC`, `double fuelPercent`, `double outsideTempC`, `double consumptionL100`, `int gear` (READ only, recomputed by `GearEstimator` whenever speed or rpm change), `bool headlightsOn`, `bool lampOil`, `bool lampCharge`, `bool lampBrake`, `bool lampCheckEngine`, `bool turnLeft`, `bool turnRight`, `bool highBeam`; `bool anyLampActive` (READ, true if any lamp/turn/highBeam is on). Setters ignore unchanged values (no signal).
  - `namespace Units { enum class Speed { Kmh, Mph }; enum class Temp { C, F }; double speed(double kmh, Speed); double temp(double c, Temp); QString speedLabel(Speed); QString tempLabel(Temp); }` plus a QObject `UnitsHelper` exposing `Q_INVOKABLE double speed(double kmh)`, `temp(double c)`, properties `speedLabel`, `tempLabel` bound to `Settings` (Task 4 wires it; until then it holds its own enums).

- [ ] **Step 1: Write failing tests** — `speedConversion`: `QCOMPARE(qRound(Units::speed(100, Units::Speed::Mph) * 1000), 62137); QCOMPARE(Units::speed(100, Units::Speed::Kmh), 100.0);` `tempConversion`: `QCOMPARE(Units::temp(90, Units::Temp::F), 194.0);` `labels`: `"km/h"`, `"mph"`, `"°C"`, `"°F"`. `setterNoSpamSignal`: `QSignalSpy` on `speedKmhChanged`, set 50 twice → count 1. `anyLamp`: set `lampOil` true → `anyLampActive` true and its notify emitted.
- [ ] **Step 2: Run** `ctest --preset dev -R tst_units` → FAIL (does not compile).
- [ ] **Step 3: Implement** the two files per Interfaces (gear stays 0 until Task 3).
- [ ] **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(core): vehicle state and unit conversions`

### Task 3: GearEstimator

**Files:**
- Create: `app/core/GearEstimator.{h,cpp}`; Modify: `app/core/VehicleState.cpp` (recompute `gear`)
- Test: `tests/tst_gear.cpp`

**Interfaces:**
- Produces: `struct GearConfig { QVector<double> ratios{4.21, 2.49, 1.66, 1.24, 1.00}; double finalDrive = 2.93; double tyreCircumferenceM = 1.952; double tolerance = 0.08; double minSpeedKmh = 5; int minRpm = 700; };` `int estimateGear(double speedKmh, int rpm, const GearConfig& cfg = {});` returns 1..N or 0 for "–". `VehicleState::setGearConfig(const GearConfig&)`.

- [ ] **Step 1: Write failing tests** — `QCOMPARE(estimateGear(50, 2076), 3); QCOMPARE(estimateGear(100, 2502), 5); QCOMPARE(estimateGear(30, 1869), 2); QCOMPARE(estimateGear(30, 3000), 1);` (30 km/h → wheel 256.1 rpm; 3000 rpm is ratio 4.00, within 8 % of 4.21). Review Focus 3: `estimateGear(0, 900) == 0`, `estimateGear(4.9, 1500) == 0`, `estimateGear(80, 800) == 0` (coasting/clutch), `estimateGear(50, 2600) == 0` (between 2nd and 3rd), `estimateGear(50, 0) == 0`, `estimateGear(-10, 2000) == 0`. Integration: `VehicleState` set speed 50, rpm 2076 → `gear() == 3` and `gearChanged` emitted once.
- [ ] **Step 2: Run** → FAIL.
- [ ] **Step 3: Implement.** wheelRpm = speedKmh × 1000 / 60 / circumference; ratio = rpm / (wheelRpm × finalDrive); pick the gear whose ratio is within ±tolerance (closest wins); otherwise 0.
- [ ] **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(core): gear estimate from rpm and speed`

### Task 4: Settings

**Files:**
- Create: `app/core/Settings.{h,cpp}`; Modify: `app/core/Units.cpp` (`UnitsHelper` reads `Settings`)
- Test: `tests/tst_settings.cpp`

**Interfaces:**
- Produces: `class Settings : QObject`, ctor `Settings(QSettings* store, QObject* parent = nullptr)` (app passes `QSettings("E46Cluster","Cluster")`, tests pass an INI file in a `QTemporaryDir`). `Q_PROPERTY`: `QString themeId` (default `"car-data"`), `QString language` (default `"en"`, accepts only `"en"`/`"bg"`, others ignored), `Units::Speed speedUnit` (default Kmh), `Units::Temp tempUnit` (default C). Every setter writes through immediately. `void cycleLanguage(); void cycleSpeedUnit(); void cycleTempUnit();`

- [ ] **Step 1: Write failing tests** — `defaults` (en, car-data, Kmh, C); `persists`: set `themeId="map-center"`, `language="bg"`, destroy, new `Settings` on same INI → values kept; `rejectsUnknownLanguage`: set `"de"` → stays `"en"`, no signal; `cycle`: `cycleLanguage()` en→bg→en.
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(core): persistent settings`

### Task 5: Strings (English / Bulgarian)

**Files:**
- Create: `app/core/Strings.{h,cpp}`, `app/i18n/en.json`, `app/i18n/bg.json` (as Qt resources `:/i18n/`)
- Test: `tests/tst_strings.cpp`

**Interfaces:**
- Produces: `class Strings : QObject` with `Q_PROPERTY(QString language ...)` and `Q_INVOKABLE QString t(const QString& key) const`. Lookup: current language → English → the key itself. QML bindings use `strings.t("key")` and must re-evaluate on language change: expose `Q_PROPERTY(int revision NOTIFY languageChanged)` and write bindings as `strings.revision, strings.t("key")` inside a helper — the implementer picks the mechanism; the test below pins the signal.
- Keys (en / bg): `menu.title` Menu/Меню, `menu.themes` Themes/Теми, `menu.carplayOnly` CarPlay only/Само CarPlay, `menu.settings` Settings/Настройки, `settings.language` Language/Език, `settings.speedUnit` Speed unit/Мерна единица за скорост, `settings.tempUnit` Temperature/Температура, `settings.restart` Restart/Рестарт, `lang.en` English/English, `lang.bg` Български/Български, `lamp.oil` Oil pressure/Налягане на маслото, `lamp.charge` Charging/Зареждане, `lamp.brake` Brake/Спирачки, `lamp.checkEngine` Check engine/Проверка на двигателя, `carplay.placeholder` CarPlay/CarPlay.

- [ ] **Step 1: Write failing tests** — `english`: `t("menu.themes") == "Themes"`; `bulgarian`: language bg → `"Теми"`; Review Focus 4: load a test table where bg lacks `menu.settings` (constructor overload `Strings(QJsonObject en, QJsonObject bg)`) → bg returns `"Settings"`; unknown key → returns the key; `signal`: switching language emits `languageChanged` once; `tablesComplete`: every key in `en.json` exists in `bg.json` (guards the shipped files).
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(core): english/bulgarian strings with fallback`

### Task 6: ThemeRegistry

**Files:**
- Create: `app/core/ThemeRegistry.{h,cpp}`
- Test: `tests/tst_themeregistry.cpp`

**Interfaces:**
- Produces: `enum class CarPlayZone { None, Full, Center, Right };` `struct ThemeInfo { QString id, name; CarPlayZone zone; QUrl entryUrl; };` `class ThemeRegistry : QObject` — `explicit ThemeRegistry(QString themesDir)`, `void rescan()`, `QList<ThemeInfo> themes() const` (sorted by name), `std::optional<ThemeInfo> find(const QString& id) const`, `ThemeInfo resolve(const QString& savedId) const` → saved theme if present, else `car-data` if present, else first theme, else the built-in fallback `{ "fallback", "Fallback", None, qrc:/qml/FallbackTheme.qml }`. Themes dir lookup in `main.cpp`: `--themes <dir>` > env `CLUSTER_THEMES_DIR` > `<app dir>/themes` > (macOS) `<bundle>/Contents/Resources/themes`.
- A folder is valid only if `theme.json` parses, `id` is non-empty and unique, `carplayZone` is one of the four words, and `entry` file exists. Invalid folders are skipped with a `qWarning` naming the folder and reason.

- [ ] **Step 1: Write failing tests** (themes written into a `QTemporaryDir`) — `scansValid` (2 good folders → 2 themes, sorted by name); `skipsBroken`: bad JSON, missing entry file, unknown zone `"left"`, duplicate id → each skipped, others kept; Review Focus 1: `resolve("deleted-theme")` returns `car-data` when present, first theme otherwise, and the fallback with `entryUrl == QUrl("qrc:/qml/FallbackTheme.qml")` for an empty dir; `zoneParsing`: `"right"` → `CarPlayZone::Right`.
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(core): theme registry with validation and fallback`

### Task 7: Buttons, long press, keyboard input

**Files:**
- Create: `app/core/Buttons.h`, `app/core/LongPressDetector.{h,cpp}`, `app/sim/KeyboardInput.{h,cpp}`
- Test: `tests/tst_longpress.cpp`

**Interfaces:**
- Produces: `enum class Button { RT, Voice }; enum class Press { Short, Long };` (registered with `Q_ENUM` in a `Q_NAMESPACE`). `class LongPressDetector` (plain C++, time in ms injected): `explicit LongPressDetector(qint64 thresholdMs = 600)`, `void press(qint64 nowMs)`, `std::optional<Press> poll(qint64 nowMs)` (returns `Long` once when held ≥ threshold), `std::optional<Press> release(qint64 nowMs)` (returns `Short` if released before threshold, otherwise `nullopt`). `class KeyboardInput : QObject` — event filter installed on the window; `R` → RT, `V` → Voice; ignores `QKeyEvent::isAutoRepeat()`; uses a 20 ms `QTimer` to call `poll`; emits `void pressed(Button, Press)`.

- [ ] **Step 1: Write failing tests** — `shortPress`: press 0, release 200 → Short; `longFiresWhileHeld`: press 0, poll 599 → nullopt, poll 600 → Long, poll 700 → nullopt, release 900 → nullopt; `doubleShort`: two press/release pairs → two Shorts; Review Focus 2: `KeyboardInput` fed via `QCoreApplication::sendEvent`: R press, then three auto-repeat press/release pairs (`autorep = true`), then a real release 700 ms later (advance with `QTest::qWait(700)`) → `QSignalSpy` sees exactly one `(RT, Long)` and no Short; `vKey`: V short → `(Voice, Short)`.
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(input): long-press detection and keyboard mapping`

### Task 8: MenuController

**Files:**
- Create: `app/core/MenuController.{h,cpp}`
- Test: `tests/tst_menu.cpp`

**Interfaces:**
- Consumes: `Settings` (Task 4), `Strings` (Task 5), `ThemeRegistry` (Task 6), `Button`/`Press` (Task 7).
- Produces: `class MenuController : QObject` — ctor `(Settings*, Strings*, ThemeRegistry*, QObject* parent = nullptr)`; `Q_PROPERTY(bool open)`, `Q_PROPERTY(QString level)` (`"root"|"themes"|"settings"`), `Q_PROPERTY(QVariantList items)` (each `{ "id": QString, "label": QString, "value": QString }` — `label` already translated, `value` shows a setting's current value or marks the active theme with `"active"`), `Q_PROPERTY(int focusIndex)`; `Q_INVOKABLE void handle(Button, Press)`; signals `themeSelected(QString id)`, `carPlayOnlyToggled()`, `restartRequested()`. Items rebuild when language, settings or the theme list change.
- Behaviour (spec, option A): closed: RT short → open at root, focus 0; RT long → `carPlayOnlyToggled`; Voice → nothing. Open: Voice short → focus+1 wrapping; Voice long → activate; RT short → back (themes/settings → root with focus on the item you came from; root → close); RT long → close entirely. Root activate: `themes` → level themes, focus = active theme; `carplayOnly` → emit `carPlayOnlyToggled` and close; `settings` → level settings, focus 0. Themes activate → `themeSelected(id)` and close. Settings activate: `language`/`speedUnit`/`tempUnit` → cycle that setting, stay with same focus; `restart` → `restartRequested`.

- [ ] **Step 1: Write failing tests** (registry on a temp dir with the four theme ids) — `openAndItems`: RT short → `open`, level root, item ids `["themes","carplayOnly","settings"]`; `wrap`: Voice short ×3 → focus 0; `enterThemes`: activate Themes → level themes, focus on index of `settings->themeId()`; `selectTheme`: focus another theme, Voice long → `themeSelected` with that id, `open == false`; `back`: in settings RT short → root with focus 2; RT short again → closed; Review Focus 5: in settings RT long → closed and `carPlayOnlyToggled` count 0; `closedRtLong`: closed RT long → `carPlayOnlyToggled` count 1; `closedVoice`: Voice short/long while closed → no state change, no signals; `settingsCycle`: activate Language → `settings->language() == "bg"`, labels now Bulgarian (`items[0].label == "Език"`), still level settings; `restart`: activate Restart → `restartRequested` once.
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(core): steering-wheel menu state machine`

### Task 9: AppController and the QML shell

**Files:**
- Create: `app/core/AppController.{h,cpp}`, `qml/MenuOverlay.qml`, `qml/FallbackTheme.qml`, `qml/components/CarPlayView.qml`, `qml/components/WarningStrip.qml`, `qml/components/GearIndicator.qml`; Modify: `app/main.cpp`, `qml/Main.qml`, `app/CMakeLists.txt`
- Test: `tests/tst_app.cpp`, `tests/tst_qml.cpp`

**Interfaces:**
- Consumes: everything from Tasks 2–8.
- Produces: `class AppController : QObject` — ctor `(Settings*, ThemeRegistry*, MenuController*, QObject* parent)`; `Q_PROPERTY(QUrl themeUrl)`, `Q_PROPERTY(QString themeId)`, `Q_PROPERTY(QString carPlayZone)` (`"none"|"full"|"center"|"right"`), `Q_PROPERTY(bool carPlayOnly)`; slots `selectTheme(QString id)` (saves to settings, sets `carPlayOnly=false`), `toggleCarPlayOnly()`, `restart()` (desktop: `QProcess::startDetached(applicationFilePath, arguments)` then quit). Connects to the menu's three signals. On start: `registry->resolve(settings->themeId())`; if the resolved id differs, it does **not** overwrite the saved id. Context properties set in `main.cpp`: `vehicle`, `units`, `strings`, `menu`, `app`, `night` (bound to `vehicle.headlightsOn`).
- QML: `Main.qml` scales a 1920×720 `Item` into the window; a `Loader` loads `app.themeUrl`; on `Loader.Error` it loads `FallbackTheme.qml` (Review Focus 1, broken QML). When `app.carPlayOnly`: a full-screen layer with `CarPlayView` (1920×(720−strip)) over `WarningStrip` (height 64). `MenuOverlay` sits on top when `menu.open`, shows `items` with the focused one highlighted. `CarPlayView` is a dark rounded rectangle showing `strings.t("carplay.placeholder")` and its pixel size. `WarningStrip`: black, speed centred (`Math.round(units.speed(vehicle.speedKmh))` + `units.speedLabel`), active lamps as labelled icons left/right, nothing else when no lamp is on.

- [ ] **Step 1: Write failing tests** — `tst_app`: `startsWithSaved` (saved `rpm-center` → `themeId == "rpm-center"`, zone `"right"`); `missingSavedKeepsSetting` (saved `gone` → resolved `car-data`, `settings->themeId()` still `"gone"`); Review Focus 5: `toggleCarPlayOnly()` → true, then `selectTheme("map-center")` → `carPlayOnly == false`, `themeId == "map-center"`, settings saved; `menuSignals`: menu RT long while closed → `carPlayOnly` true. `tst_qml` (offscreen `QQmlApplicationEngine`, real context objects, themes dir from the build tree): `mainLoadsWithoutWarnings` (collect `QQmlEngine::warnings`, expect none); `brokenThemeFallsBack`: temp themes dir with a valid `theme.json` whose `Theme.qml` has a syntax error → the Loader ends up showing `FallbackTheme` (find object by `objectName: "fallbackTheme"`); `carPlayOnlyLayer`: set `app.carPlayOnly` → object `"warningStrip"` visible and `"carPlayView"` height == 656.
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(ui): app controller, shell, menu overlay, CarPlay-only mode`

### Task 10: The four built-in themes

**Files:**
- Create: `qml/components/RoundGauge.qml`, `themes/car-data/{theme.json,Theme.qml}`, `themes/carplay-only/{…}`, `themes/map-center/{…}`, `themes/rpm-center/{…}`
- Test: extend `tests/tst_qml.cpp`

**Interfaces:**
- Consumes: module `Cluster` (`RoundGauge`, `CarPlayView`, `WarningStrip`, `GearIndicator`), context properties from Task 9.
- Produces: `RoundGauge { property real value; property real min; property real max; property real redFrom; property string label; property string unit }` — needle clamps to `[min,max]`. Layouts (all 1920×720, black background, `night` dims non-red colours): `car-data` zone none — speedometer left, rpm right, centre: gear, coolant, fuel, outside temp, consumption; `carplay-only` zone full — `CarPlayView` 1920×656 + `WarningStrip`; `map-center` zone center — speedometer left (480 wide), `CarPlayView` centre 960×720, rpm right (480 wide); `rpm-center` zone right — speedometer left (480), rpm centre (480) with `GearIndicator`, `CarPlayView` right 960×720. Every theme shows active warning lamps somewhere. These are first drafts; the owner's drawings replace them later.

- [ ] **Step 1: Write failing tests** — `eachThemeLoads` (data-driven over the four ids: load via registry + `Loader`, no warnings); `gaugeClamps`: set `vehicle.rpm = 9000` → `RoundGauge` with `objectName: "rpmGauge"` has `needleValue == 7000`; `zonesMatch`: for each theme, `CarPlayView` count/size matches its zone (none: 0; full: 1920×656; center/right: 960×720).
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(themes): four built-in themes`

### Task 11: Simulator panel and demo drive

**Files:**
- Create: `app/sim/SimulatorSource.{h,cpp}`, `qml/SimulatorPanel.qml`; Modify: `app/main.cpp` (show panel when `CLUSTER_SIMULATOR`), README (panel section)
- Test: `tests/tst_sim.cpp`

**Interfaces:**
- Consumes: `VehicleState` (Task 2).
- Produces: `class SimulatorSource : QObject` — ctor `(VehicleState*, QObject* parent)`; `Q_PROPERTY(bool demo)`; `Q_INVOKABLE` setters mirror every `VehicleState` writable property; `void step(int dtMs)` advances the demo deterministically (no random): accelerate through gears 1→5 with shifts at 5500 rpm (rpm derived from speed via the same `GearConfig` so the gear estimate works), cruise, brake to 0, repeat; coolant warms 20→90 °C over the first 120 s; a 33 ms `QTimer` calls `step(33)` while `demo` is on. Panel window (~420×720): sliders speed 0–260, rpm 0–7000, coolant 40–130, fuel 0–100, outside −20–45, consumption 0–30; checkboxes for every lamp, turn signals, high beam, headlights (night); a "Demo drive" switch; hint text "R = R/T, V = Voice (hold 0.6 s = long)".

- [ ] **Step 1: Write failing tests** — `demoRanges`: demo on, 3 simulated minutes of `step(33)` → speed always in [0, 200], rpm in [0, 6500], at least one moment in each gear 1..5 by `vehicle.gear()`; `deterministic`: two sources stepped identically → identical speed/rpm sequences; `manualSet`: `setSpeedKmh(88)` → `vehicle->speedKmh() == 88`; `demoOffStops`: demo off → `step` changes nothing.
- [ ] **Step 2: Run** → FAIL. **Step 3: Implement.** **Step 4: Run** → PASS.
- [ ] **Step 5: Commit** — `feat(sim): simulator panel and demo drive`

### Task 12: Packaging for macOS and Windows

**Files:**
- Modify: `app/CMakeLists.txt` (install rules + deploy), `.github/workflows/ci.yml` (artifacts), `README.md`

**Interfaces:**
- Produces: `cmake --install build/release --prefix dist` yields a runnable app: macOS `dist/cluster.app` with themes in `Contents/Resources/themes` (via `macdeployqt` through `qt_generate_deploy_qml_app_script` when available, else a `macdeployqt` post-install step); Windows `dist/bin/cluster.exe` + Qt DLLs/QML via `windeployqt` + `dist/bin/themes`. CI uploads `cluster-macos-arm64.zip` and `cluster-windows-x64.zip`.

- [ ] **Step 1: Linux check** — `cmake --install build/release --prefix /tmp/dist` then `QT_QPA_PLATFORM=offscreen timeout 5 /tmp/dist/bin/cluster --themes /tmp/dist/bin/themes; test $? -eq 124` (still running after 5 s = started fine).
- [ ] **Step 2: Implement install/deploy rules and CI artifact upload.**
- [ ] **Step 3: Verify CI** — after the repo is pushed, all three jobs green and both zips downloadable. Until then, Step 1 is the local proof.
- [ ] **Step 4: README** — "Run without building": download the zip from the CI run; macOS first launch needs right-click → Open (unsigned app).
- [ ] **Step 5: Commit** — `build: packaging for macOS and Windows`
