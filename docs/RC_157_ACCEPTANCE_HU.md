# 1.0.0 kiadásjelölt – 157-es build, élő gitáros tesztjegyzőkönyv

**Jelölt:** `1.0.0-rc.1`, build 157

**Forrás:** [`47aa8ef126e3271a7edec55df95a92fd70cc9593`](https://github.com/RobCZart82/StringScale-Tuner/commit/47aa8ef126e3271a7edec55df95a92fd70cc9593)

**Automatikus ellenőrzés:** [Desktop preview](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004045) · [Core DSP](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004085)

| Platform | Telepítő | Telepített fájlok leltára | Fejlesztői csomag |
| --- | --- | --- | --- |
| Windows x64 | [EXE + SHA256 + JSON](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004045/artifacts/17941268653) | [Windows audit](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004045/artifacts/17942455337) | [Windows ZIP](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004045/artifacts/17941991866) |
| macOS Apple Silicon | [PKG + SHA256 + JSON](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004045/artifacts/17942288690) | [macOS audit](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004045/artifacts/17942680986) | [macOS ZIP](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/52025004045/artifacts/17943070270) |

A GitHub Actions letöltései a futás megőrzési idejéig érhetők el. A két
telepítőcsomag tartalmát egyazon könyvtárba kicsomagolva ellenőrizd az
azonosítókat és a fájlokat a repository gyökérkönyvtárából:

```sh
python3 scripts/verify_release_assets.py /path/to/installers \
  --version 1.0.0-rc.1 --revision 47aa8ef126e3271a7edec55df95a92fd70cc9593 --build-number 157
```

Windowson ugyanez egy sorban, `python` paranccsal is futtatható.

## Tiszta telepítés

A két automatikus ellenőrzés sikeres. A kézi próbák eredménye még nyitott.
A ZIP kibontása után az EXE vagy PKG telepítőt indítsd. A csomagoknak nincs
kiadói aláírásuk. Jegyezd fel a rendszer figyelmeztetéseit.
## Eltérések és összesítés

Ha nincs megfelelő hangszer vagy referenciajel, jelöld a próbát kihagyottnak.
A #60 javítását a 690–699,9 Hz-es automatikus teszt ellenőrzi.
A kézi próbánál csak ténylegesen mért értékeket adj meg.

| Rendszer | Profil és húr | Lépések | Várt és tapasztalt eredmény | Ismételhető? |
| --- | --- | --- | --- | --- |
| Windows | — | — | — | — |
| macOS | — | — | — | — |

**Windows összesítés** – nyitott

**macOS összesítés** – nyitott

A [hardveres naplóba](HARDWARE_TEST_RESULTS_HU.md) a 157-es build azonosítójával kerüljenek az eredmények.

A fejlesztői csomag runtime-leltárát a
[függőségi és forrásmellékletek](THIRD_PARTY_NOTICES.md) útmutatója szerint
lehet egyeztetni. A végleges, címkézett buildhez ezt meg kell ismételni.
A stabil kiadás menete a [kiadási ellenőrzőlistában](RELEASE_CHECKLIST_HU.md) szerepel.
