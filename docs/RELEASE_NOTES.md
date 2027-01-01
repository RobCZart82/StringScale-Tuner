# StringScale Tuner 1.0.0 – release draft

[Magyar](RELEASE_NOTES_HU.md)

The new Windows installer and developer ZIP require the
[Microsoft Visual C++ v14 Redistributable (x64)](https://aka.ms/vc14/vc_redist.x64.exe).
If setup detects an outdated or missing runtime, install the Microsoft package
and run setup again. macOS does not need this prerequisite.

Standalone guitar and bass tuner. Choose the EXE for Windows x64 or
the PKG for Apple Silicon Macs. Neither installer is publisher-signed.
The macOS package is not notarized. Allow microphone access on first use.
[Installation instructions](INSTALLERS.md).

- Set the A4 reference from 430 to 450 Hz in 0.1 Hz steps under Audio.
- Pitch detection checks recent samples before refreshing the display and tracks rising notes smoothly near the upper limit.
- The app includes a high-contrast icon and illustrated English and Hungarian PDF manuals.

Play one string at a time. This release covers the standalone app only.
It excludes VST3, AU, Linux, Intel Mac and native Windows ARM64 builds.

---

## StringScale Tuner 0.2.0-alpha.1

[Magyar](RELEASE_NOTES_HU.md)

Published on 2026-11-07 for Windows x64 and macOS on Apple Silicon.
[Release and downloads](https://github.com/RobCZart82/StringScale-Tuner/releases/tag/v0.2.0-alpha.1).


StringScale Tuner is a free standalone guitar and bass tuner. It shows input
level, an analog ±50-cent needle, and a pitch scale with string numbers. The
measured note and octave appear separately from the target string.

- Guitar and bass presets include Standard, Drop D, E-flat, Open G and DADGAD.
- Select an input device and channel. The app remembers the channel for each device.
- Choose English or Hungarian, light or dark appearance, and one of four interface sizes.
- After digital clipping, the tuner waits for a fresh window of clean audio
  before showing a pitch again.

## Installation

Choose the Windows EXE or macOS PKG for your platform. See the
[installer guide](INSTALLERS.md) and the [English or Hungarian manual](manuals/README.md).
Allow microphone access if prompted. The Windows installer has no publisher
signature. The macOS app is ad-hoc signed and the package is unsigned and
not notarized. The operating system may display a security prompt.

## Validation and known limits

On November 6, Robert reported successful use on macOS and Windows after the
clipping fix. The exact build and system configurations for this round were
not supplied. Earlier, configuration-specific trials are recorded in the
[hardware results](HARDWARE_TEST_RESULTS_HU.md). Bass, alternate tunings and
additional devices still need broader hardware coverage. This preview targets
Windows x64 and macOS arm64. VST3 and other platform builds remain planned work.

Published source revision `4932abdd12c11545d92dd12ba3ab7b02e087cfca`, Desktop
preview build 84. The next stable candidate follows the
[1.0.0 acceptance plan](RELEASE_1_0_AUDIT.md).
