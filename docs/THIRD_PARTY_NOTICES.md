# StringScale Tuner 1.0.0 dependency notices

This inventory applies to the native-audio packages after build 169.
StringScale Tuner's original code is provided under the MIT licence in LICENSE.
The Qt runtime has separate terms. The application is provided without warranty.

## Shared Qt 6.8.3 libraries

This application uses the open-source Qt libraries under the GNU Lesser
General Public License version 3. See licenses/LGPL-3.0-only.txt and
licenses/GPL-3.0-only.txt. Qt and its contributors retain their copyrights.
Component attributions and upstream terms are in licenses/QT-THIRD-PARTY-NOTICES.txt.
The notices cover full source modules, including optional code absent from the binaries.

| Source module | Shipped components |
| --- | --- |
| qtbase | Core, Gui, Widgets, Network, DBus on macOS, platform, style, input, network, TLS and raster image plugins |
| qtmultimedia | Multimedia, Windows or Darwin media plugin |
| qtsvg | SVG library, SVG icon engine and image plugin |
| qttranslations | Qt translations |

The libraries are dynamically linked. No source patches are applied by the
project. Qt deployment adjusts paths and the macOS bundle is ad-hoc signed.
See licenses/RUNTIME_LIBRARY_REPLACEMENT.md for rebuilding, replacing and
debugging shared libraries. The application imposes no restriction on
reverse engineering for debugging such modifications.

The [release page](https://github.com/RobCZart82/StringScale-Tuner/releases)
is the distribution point for the installers and matching
StringScaleTuner-Qt-6.8.3-sources.zip with its SHA256 file.
The four archive URLs and hashes are also in licenses/RUNTIME_SOURCES.json.
For rebuilds use [Qt's source instructions](https://doc.qt.io/qt-6.8/build-sources.html)
and the [application build guide](https://github.com/RobCZart82/StringScale-Tuner/blob/main/docs/BUILD.md).

## Audio and Windows prerequisites

The tuner captures PCM using QAudioSource. Packages retain the native
Windows or Darwin plugin and exclude the FFmpeg plugin and codec libraries.
See [Qt Multimedia backends](https://doc.qt.io/qt-6.8/qtmultimedia-index.html).
Older packages including build 169 used a different inventory. Retain the
[original alpha sources](https://github.com/RobCZart82/StringScale-Tuner/releases/tag/v0.2.0-alpha.1)
for that release.

Windows requires Microsoft's Visual C++ v14 Redistributable (x64) separately.
The installer offers to open the [Microsoft download](https://aka.ms/vc14/vc_redist.x64.exe)
if needed. Microsoft supplies this runtime under its own terms. Neither
the redistributable installer nor its runtime DLLs are bundled here.
See [Microsoft's distribution guidance](https://learn.microsoft.com/en-us/cpp/windows/redistributing-visual-cpp-files).

## Release verification

The packaging script and ZIP verifier compare third-party binaries with the
reviewed Qt subset in scripts/qt-6.8.3-runtime.json. Changing Qt, plugins,
deployment tools or signing can require a new review. Never replace hashes
without comparing the binaries to their supplier. Prepare the source ZIP with
scripts/prepare_release_sources.py. Before publication compare the final tagged
inventory, verify the two source attachments and keep them available for as
long as the corresponding binaries are distributed.
