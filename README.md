# StringScale Tuner

**Published download:** `v0.2.0-alpha.1` · **Default source build on `main`:** `1.0.0`.

English | [Magyar](README_HU.md)

![StringScale Tuner on macOS — dark theme, SSL 2+ input, E2 guitar string in tune](docs/images/tuner-screenshot.png)

**Original, independent, open-source guitar and bass tuner.**

The [public alpha](https://github.com/RobCZart82/StringScale-Tuner/releases/tag/v0.2.0-alpha.1) retains the Apple Silicon installer and source bundle. The old Windows installer has been withdrawn.

The new Windows installer and developer ZIP require the
[Microsoft Visual C++ v14 Redistributable (x64)](https://aka.ms/vc14/vc_redist.x64.exe).
If setup detects an outdated or missing runtime, install the Microsoft package
and run setup again. macOS does not need this prerequisite.

Robert reports that both the installer and app work on Windows 10 (Intel) and
macOS Tahoe (M1). Installation requires the approval steps associated with
unsigned software. Earlier real-instrument trials cover six-string standard
tuning and ±25–40 cent offsets on Mac/SSL 2+ and Windows 10/UCG-102.
See [hardware results and their scope](docs/HARDWARE_TEST_RESULTS_HU.md).

Desktop builds, DSP/capture regressions, GUI previews and installer smoke tests
are checked in CI. Other instruments, interfaces and OS configurations need
broader hardware testing.

## Installation approval

The public alpha is unsigned. On Windows, an unrecognized-app warning can offer
**More info → Run anyway**. On macOS, after an initial blocked attempt, use
**System Settings → Privacy & Security → Open Anyway** for the intended installer
or app. [Step-by-step installation help](docs/INSTALLERS.md#installing-the-unsigned-preview)
covers both systems and different security alerts.

## Concept

- **Middle:** classic semicircular analog needle for **−50 to +50 cents**, with
  a clamped needle and text warning for deviations beyond the visible range.
- **Bottom:** horizontal *logarithmic* pitch map, rising from left (low) to
  right (high); **string numbers above**, **note + octave below**; **one theme-colored
  circular indicator precisely on the scale line** driven by detected pitch.
- **Top:** RMS level with minimum gate, peak warning and digital clipping.
- **Tuning selection:** six-string E standard, Drop D, Eb, Open G, DADGAD,
  seven-string guitar, four- and five-string bass.
- Input device and per-device channel selection, configurable level gates, persistent light/dark theme.
- Fixed proportional 75/100/125/150% UI sizes, with screen-fit limits.
- Child-readable Hungarian/English interface; measured note and octave, no measured Hz readout on the main display.
- Standard manufacturer numbering: highest string = 1, lowest = 6/7 or 4/5.
- No AP Tuner proprietary code, trademark assets, or graphics are used.

## Build — Windows/macOS/Linux development

Requirements:

- C++20 compiler (MSVC 2022, recent Clang or GCC)
- CMake 3.21+
- Qt 6.5+ with **Widgets**, **Multimedia** and **SVG** modules (open-source Qt license
  obligations apply, including LGPLv3 where applicable)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

With Qt Creator, open `CMakeLists.txt`, select a kit that includes Qt Multimedia,
then configure and run the `StringScaleTuner` target. On macOS, allow microphone
access. Select the connected instrument input or microphone from the `Input`
list, then pluck a string. This is still an experimental build.

### DSP tests without Qt

```bash
cmake -S . -B build-core -DSTRINGS_BUILD_GUI=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-core --config Release
ctest --test-dir build-core -C Release --output-on-failure
```

The core tests run on Windows, macOS and Linux in GitHub Actions.
The **Desktop preview** workflow additionally builds and packages the full Qt
application for Windows x64 and macOS arm64. See [the preview guide](docs/PREVIEW.md)
for artifact download and manual testing. The ZIPs are experimental archives; separate unsigned EXE/PKG installer artifacts
are built and smoke-tested by the same workflow. See [installer details](docs/INSTALLERS.md).
The first implementation of the accepted GUI redesign is documented in [the development log](docs/DEVELOPMENT_LOG_HU.md)
with further real-instrument testing required beyond the documented configurations.

## Implementation

- `src/pitch_detector.*`: independent YIN-family implementation using
  cumulative mean-normalized differences and parabolic lag interpolation.
- `src/tuning.*`: fixed pitch references, string numbering, nearest-string
  calculation and cents.
- `src/audio_capture.*`: Qt Multimedia audio input, normalized samples,
  anti-alias low-pass + downsampling to 12 kHz, level measuring and pitch smoothing.
- `src/tuner_widgets.*`: self-painted high-DPI vector instrument widgets.
- `src/main_window.*`: profiles, device controls, live readouts, settings.
- `tests/pitch_detector_test.cpp`: deterministic generated test tones.

**Audio caveats:** Performance, pitch precision, octave tracking, realtime
latency and input-device behavior need validation with actual DI guitar and
bass across macOS/Windows. The YIN-family method is implemented from the
published algorithmic ideas, not copied from any prior tuner project.
The displayed "cent" meter targets the nearest *string reference*, not the
nearest chromatic note. Measured note/octave and target number remain visible
separately. The app cannot identify the intended physical string: an unintended
octave can coincide with another valid string reference.

**Measurement:** a 0 cent target is based on the selected tuning preset and A4
calibration. Set it in **Audio → A4 reference** from 430 to 450 Hz in 0.1 Hz
steps (default 440 Hz). The audio amplitude gate is not the same as a pitch-confidence
gate. A valid estimate must pass both; brief uncertainty is bridged by a bounded
220 ms hold. When the meter reports clipping, pitch clears and resumes after
a fresh window of clean audio.

See `docs/ARCHITECTURE.md` and `docs/ROADMAP.md` for technical details and the
planned release-quality work.

## Documentation

See the [documentation index](docs/README.md) for English guides, Hungarian
translations, manuals and historical validation records. English is the default
repository documentation language; the application supports both English and Hungarian.

## Rights

Our original source code is MIT-licensed. Qt is a separate third-party
framework with its own license requirements; LGPLv3 compliance may be needed
for publicly distributed binaries. Do not incorporate AP Tuner source code,
logos, UI artwork or protected names without permission.

No warranty; not an accuracy-certified instrument. The documented successful
hardware trials do not establish performance on all instruments or interfaces.

Release preparation: [checklist](docs/RELEASE_CHECKLIST.md) · [hardware test sheet](docs/TEST_CHECKLIST_HU.md).

Fresh builds use version `1.0.0` with an empty `STRINGS_PRERELEASE`. When reusing an RC build directory, pass `-DSTRINGS_PRERELEASE=` to clear the cached suffix. [Draft 1.0.0 release notes](docs/RELEASE_NOTES.md).
