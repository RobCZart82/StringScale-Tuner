# Application icon

The Hangvilla Eredeti V2 artwork has a transparent background. Both SVGs
come from the original artwork package, alongside the matching native icons.

| Background | Qt vector | Windows | macOS |
| --- | --- | --- | --- |
| Light | app-icon.svg | StringScaleTuner.ico | StringScaleTuner.icns |
| Dark | app-icon-cream.svg | StringScaleTuner-cream.ico | StringScaleTuner-cream.icns |

Qt renders the navy or cream vector at launch and when the system colour
scheme changes. Unknown schemes use navy. The in-app theme is independent.
The Windows executable, shortcuts, installer and macOS bundle use the fixed
navy artwork. Finder, Explorer and other system surfaces may display this
fixed icon even while the application is running.

The native files are the supplied originals. To regenerate replacements after
editing the SVGs, run the following on macOS with Pillow, Qt and the Apple
command-line tools installed. The normal build requires no icon generation.

    python3 scripts/generate_app_icons.py --qt-root /path/to/Qt/6.8.3/macos
