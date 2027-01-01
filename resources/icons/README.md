# Application icon

The two original Hangvilla Eredeti V2 SVGs have transparent backgrounds.
The shared painter in `src/icon_painter.hpp` draws a rounded contrasting
tile behind the artwork so it stays visible regardless of the desktop
wallpaper or shell background.

| Surface | Artwork | Tile |
| --- | --- | --- |
| Finder, Windows Explorer, installer and shortcuts | Cream | Navy |
| Qt application, dark system theme | Cream | Navy |
| Qt application, light or unknown system theme | Navy | Cream |

Qt follows system theme changes independently of the in-app theme.
The native files are `StringScaleTuner.icns` and `StringScaleTuner.ico`.
The original transparent cream native files with the `-cream` suffix
are reference assets only.

Regenerate both native files on macOS with Pillow, Qt and the Apple
command-line tools installed. The normal build requires no icon generation.

    python3 scripts/generate_app_icons.py --qt-root /path/to/Qt/6.8.3/macos
