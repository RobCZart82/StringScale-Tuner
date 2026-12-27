# 1.0.0 kiadásjelölt – kézi elfogadási lap

A [157-es build tesztlapja](RC_157_ACCEPTANCE_HU.md) tartalmazza az aktuális próbákat. Ez a lap a 153-as buildhez tartozik.

**Jelölt:** `1.0.0-rc.1`, build 153  
**Forrás:** [`ec3d657732d00bbcb950ef389b27d02c09a407dc`](https://github.com/RobCZart82/StringScale-Tuner/commit/ec3d657732d00bbcb950ef389b27d02c09a407dc)  
**Automatikus ellenőrzés:** [Desktop preview](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798713) · [Core DSP](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798668)

| Platform | Telepítő | Telepített fájlok leltára | Fejlesztői csomag |
| --- | --- | --- | --- |
| Windows x64 | [EXE + SHA256 + JSON](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798713/artifacts/15844290520) | [Windows audit](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798713/artifacts/15844425189) | [Windows ZIP](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798713/artifacts/15842641676) |
| macOS Apple Silicon | [PKG + SHA256 + JSON](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798713/artifacts/15844122382) | [macOS audit](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798713/artifacts/15842467822) | [macOS ZIP](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/47338798713/artifacts/15844147469) |

Az Actions letöltések a futás megőrzési idejéig érhetők el. A két
telepítőcsomag tartalmát egyazon könyvtárba kicsomagolva ellenőrizd az
azonosítókat és a fájlokat a repository gyökérkönyvtárából:

```sh
python3 scripts/verify_release_assets.py /path/to/installers \
  --version 1.0.0-rc.1 --revision ec3d657732d00bbcb950ef389b27d02c09a407dc --build-number 153
```

Windowson ugyanez egy sorban, `python` paranccsal is futtatható.

## Kézi jegyzőkönyv

Próbánként rögzítsd a dátumot, az OS verzióját, az interfészt, az aktív
csatornát, a hangszert vagy referenciajelet és a buildszámot. Eredményként
írd be, hogy sikeres, sikertelen vagy nem alkalmazható. A hangolási próbák
előtt jegyezd fel a centeltérés és a beállási idő elfogadási határait.

| Próba | Windows x64 | macOS arm64 | Mit érdemes feljegyezni? |
| --- | --- | --- | --- |
| Telepítés és első indítás | Nyitott | Nyitott | Telepítő eredménye, Névjegy verziója és forrásazonosítója |
| Frissítés a nyilvános alpháról | Nyitott | Nyitott | Profil, nyelv és bemeneti beállítások megmaradása |
| Hirdetett hangolási profilok, benne B0 és B1 | Nyitott | Nyitott | Referencia, centeltérés, stabil kijelzésig eltelt idő |
| Interfész kihúzása és visszadugása | Nyitott | Nyitott | Régi kijelzés törlése, aktív eszköz és csatorna visszaállása |
| Korábbi hang kijelzésének lejárata (#58) | Nyitott | Nyitott | Pengess meg egy húrt, majd némítsd el. Figyeld meg a kijelzés törlését és a következő hang felismerését. |
| Gyenge és túlvezérelt bemenet | Nyitott | Nyitott | Jelszintjelzés, a hangmagasság-kijelzés törlése és helyreállása |
| Mikrofonengedély megtagadása és visszaadása | Nyitott | Nyitott | Állapotjelzés és a helyreállítás menete |
| Eltávolítás az adott platformon | Nyitott | Nyitott | Az alkalmazás eltávolítása és a megmaradt beállítások |

A [korábbi kétplatformos visszajelzések](HARDWARE_TEST_RESULTS_HU.md)
között van olyan próba, amelynél nincs megadva a buildszám. A 153-as
jelölt eredményeit ehhez a futáshoz kötve rögzítsd.

A fejlesztői csomag runtime-leltárát a
[függőségi és forrásmellékletek](THIRD_PARTY_NOTICES.md) útmutatója szerint
lehet egyeztetni. A végleges, címkézett buildhez ezt meg kell ismételni.
A stabil kiadás menete a [kiadási ellenőrzőlistában](RELEASE_CHECKLIST_HU.md) szerepel.
