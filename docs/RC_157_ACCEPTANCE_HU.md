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

A két automatikus ellenőrzés sikeres. Robert visszajelzése szerint a 157-es build telepítője és a hangoló is jól működött Windows x64-en és macOS Apple Siliconon.
A ZIP kibontása után az EXE vagy PKG telepítőt indítsd. A csomagoknak nincs
kiadói aláírásuk. Jegyezd fel a rendszer figyelmeztetéseit.
A [korábbi példány eltávolítása](INSTALLERS_HU.md) után megmaradhatnak a beállítások.
Új helyi felhasználóval üres profilt próbálhatsz ki a saját beállításaid törlése nélkül.
Az alpháról frissítést külön próbában végezd.

| Környezet | Windows x64 | macOS Apple Silicon |
| --- | --- | --- |
| Dátum és rendszerverzió | — | — |
| Verzió és forrásazonosító a Névjegyből, buildszám a fájlnévből | — | — |
| Interfész, bemenet és csatorna | — | — |
| Gitár, hangszedő, hangolás | — | — |
| A4 és összehasonlító hangoló | — | — |
| Elfogadható eltérés és beállási idő | — | — |

## Kézi jegyzőkönyv

Próbánként rögzítsd a dátumot, az OS verzióját, az interfészt, az aktív
csatornát, a hangszert vagy referenciajelet és a buildszámot. Eredményként
írd be, hogy sikeres, sikertelen vagy nem alkalmazható. A hangolási próbák
előtt jegyezd fel a centeltérés és a beállási idő elfogadási határait.

| Próba | Windows x64 | macOS arm64 | Mit érdemes feljegyezni? |
| --- | --- | --- | --- |
| Telepítés és első indítás | Sikeres | Sikeres | A tiszta profilról és a Névjegy adatairól nincs külön visszajelzés |
| Standard E húronként | Nyitott | Nyitott | E2, A2, D3, G3, B3, E4. Halk és erős pengetés, téves oktáv, mutatóingadozás |
| Drop D és gyors húrváltás | Nyitott | Nyitott | D2 felismerése, némítás után az új húr követése |
| Nyelv, újraindítás, kézikönyvek | Nyitott | Nyitott | Magyar és angol felület, beállítások megőrzése, mindkét PDF megnyitása |
| Frissítés a nyilvános alpháról | Nyitott | Nyitott | Profil, nyelv és bemeneti beállítások megmaradása |
| Hirdetett hangolási profilok, benne B0 és B1 | Nyitott | Nyitott | Referencia, centeltérés, stabil kijelzésig eltelt idő |
| Interfész kihúzása és visszadugása | Nyitott | Nyitott | Régi kijelzés törlése, aktív eszköz és csatorna visszaállása |
| Korábbi hang kijelzésének lejárata (#58) | Nyitott | Nyitott | Pengess meg egy húrt, majd némítsd el. Figyeld meg a kijelzés törlését és a következő hang felismerését. |
| Gyenge és túlvezérelt bemenet | Nyitott | Nyitott | Jelszintjelzés, a hangmagasság-kijelzés törlése és helyreállása |
| Mikrofonengedély megtagadása és visszaadása | Nyitott | Nyitott | Állapotjelzés és a helyreállítás menete |
| Eltávolítás az adott platformon | Nyitott | Nyitott | Az alkalmazás eltávolítása és a megmaradt beállítások |

## Eltérések és összesítés

Ha nincs megfelelő hangszer vagy referenciajel, jelöld a próbát kihagyottnak.
A #60 javítását a 690–699,9 Hz-es automatikus teszt ellenőrzi.
A kézi próbánál csak ténylegesen mért értékeket adj meg.

| Rendszer | Profil és húr | Lépések | Várt és tapasztalt eredmény | Ismételhető? |
| --- | --- | --- | --- | --- |
| Windows | — | — | — | — |
| macOS | — | — | — | — |

**Windows összesítés** – a telepítő és a hangoló működése megerősítve.

**macOS összesítés** – a telepítő és a hangoló működése megerősítve.

A [hardveres napló](HARDWARE_TEST_RESULTS_HU.md) tartalmazza a visszajelzést. A nyitott sorokhoz nem érkezett külön eredmény.

A fejlesztői csomag runtime-leltárát a
[függőségi és forrásmellékletek](THIRD_PARTY_NOTICES.md) útmutatója szerint
lehet egyeztetni. A végleges, címkézett buildhez ezt meg kell ismételni.
A stabil kiadás menete a [kiadási ellenőrzőlistában](RELEASE_CHECKLIST_HU.md) szerepel.
