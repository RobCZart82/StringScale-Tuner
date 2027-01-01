# StringScale Tuner

**Publikált letöltés:** `v0.2.0-alpha.1` · **A `main` alapértelmezett buildje:** `1.0.0`.

[English](README.md) | Magyar

![StringScale Tuner macOS-en](docs/images/tuner-screenshot.png)

**Önálló, eredeti, nyílt forráskódú gitár- és basszushangoló.**

A [nyilvános alpha kiadásban](https://github.com/RobCZart82/StringScale-Tuner/releases/tag/v0.2.0-alpha.1) a macOS Apple Silicon telepítő és a forráscsomag elérhető. A régi Windows-telepítőt visszavontuk.

Az új Windows x64 telepítőhöz és a fejlesztői ZIP-hez szükséges a
[Microsoft Visual C++ v14 Redistributable (x64)](https://aka.ms/vc14/vc_redist.x64.exe).
Ha a telepítő hiányzó vagy régi verziót jelez, telepítsd a Microsoft csomagját,
majd indítsd újra a hangoló telepítőjét. A macOS-változathoz ez nem szükséges.

Robert a publikált telepítőt és az alkalmazást Windows 10-es Intel gépen,
valamint macOS Tahoe alatt M1-en is sikeresen kipróbálta. Telepítéskor az
aláírás nélküli szoftverhez kapcsolódó jóváhagyási lépések megjelentek.
A korábbi Mac/SSL 2+ és Windows 10/UCG-102 próbák a hat standard húrt és a
±25–40 centes eltéréseket is érintették.
Részletek a [hardveres visszajelzésekben](docs/HARDWARE_TEST_RESULTS_HU.md).

A CI az asztali buildet, a DSP- és hangbemeneti regressziókat, a GUI-előnézeteket
és a telepítőpróbákat ellenőrzi. További hangszerek, interfészek és
rendszerkonfigurációk még szélesebb hardveres tesztelést igényelnek.

## Telepítési jóváhagyás

A nyilvános alpha kiadói aláírás nélküli. Windows alatt az ismeretlen program
figyelmeztetésében a **További információ → Futtatás mindenképpen** lehetőség
jelenhet meg. Macen az első blokkolás után a **Rendszerbeállítások → Adatvédelem
és biztonság → Megnyitás mindenképpen** útvonalon engedélyezhető a kiválasztott
telepítő vagy alkalmazás. A [részletes telepítési segítség](docs/INSTALLERS_HU.md#az-aláíratlan-próbaverzió-telepítése)
mindkét rendszer lépéseit és a más jellegű riasztásokat is ismerteti.

## Működés

- Középen félköríves analóg mutató −50 és +50 cent között; nagyobb eltérésnél
  a mutató a skála szélén marad, szöveges figyelmeztetéssel.
- Alul balról jobbra emelkedő, logaritmikus hangmagasságskála: fent húrszám,
  lent hangnév és oktáv, a skálavonalon a mért hangot követő körjelölő.
- Felül RMS-jelszint, minimumküszöb, csúcsszintjelzés és digitális túlvezérlés.
- Hat húros standard, Drop D, Eb, Open G, DADGAD, hét húros gitár,
  négy- és öt húros basszusprofil.
- Bemeneti eszköz és eszközönként mentett csatorna; állítható jelszintküszöbök.
- Mentett világos/sötét téma és arányos 75/100/125/150%-os, kijelzőhöz korlátozott méret.
- Jól olvasható magyar/angol felület, hangnévvel és oktávval, a fő kijelzőn Hz-ben megadott mért érték nélkül.
- A legmagasabb húr az 1., a legmélyebb a 6/7. vagy 4/5.
- Nem használ AP Tuner-kódot, védjegygrafikát vagy másolt felületi elemeket.

## Fordítás Windows/macOS/Linux fejlesztéshez

C++20 fordító (MSVC 2022, friss Clang vagy GCC), CMake 3.21+ és Qt 6.5+
Widgets, Multimedia, Svg modul szükséges. A Qt külön licencfeltételei érvényesek.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Qt Creatorban a CMakeLists.txt fájlt nyisd meg, Multimedia modult tartalmazó
kittel, majd indítsd a StringScaleTuner célt. macOS-en engedélyezd a mikrofont.
Válaszd ki a hangszerbemenetet vagy mikrofont, és pengess meg egy húrt.

### Qt nélküli motortesztek

```bash
cmake -S . -B build-core -DSTRINGS_BUILD_GUI=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-core --config Release
ctest --test-dir build-core -C Release --output-on-failure
```

A motortesztek Windows, macOS és Linux alatt futnak a GitHub Actionsben.
A Desktop preview Windows x64 és macOS arm64 alkalmazást csomagol;
a [próbaverzió útmutatója](docs/PREVIEW_HU.md) ismerteti a letöltést.
A külön, kiadói aláírás nélküli EXE/PKG [teszttelepítőket](docs/INSTALLERS_HU.md)
szintén ez a workflow építi és ellenőrzi. A GUI fejlődését a
[fejlesztési napló](docs/DEVELOPMENT_LOG_HU.md) rögzíti.

## Megvalósítás és mérési korlátok

- `src/pitch_detector.*`: önálló YIN-családú motor, normalizált különbséggel
  és parabolikus periódusbecsléssel.
- `src/tuning.*`: referenciahangok, húrszámok, legközelebbi húr és centeltérés.
- `src/audio_capture.*`: Qt hangbemenet, normalizálás, aliasvédő aluláteresztés,
  12 kHz-es elemzés, jelszintmérés és hangmagasság-simítás.
- `src/tuner_widgets.*`: saját rajzolású vektoros műszerek.
- `src/main_window.*`: profilok, bemenet, kijelzés, beállítások.
- `tests/pitch_detector_test.cpp`: determinisztikus, generált teszthangok.

A pontosság, oktávkövetés, késleltetés és eszközkezelés további valódi DI gitár-
és basszuspróbát igényel. A motor publikált algoritmikus elvekre épül,
nem más hangolóprogram másolata. A centmérő a legközelebbi kiválasztott
húrreferenciához mér, nem a legközelebbi kromatikus hanghoz. A mért hang/oktáv
és célhúr külön látszik. A program nem tudja, melyik fizikai húrt akartad
hangolni; egy téves oktáv másik érvényes húrreferenciával is egyezhet.

A 0 cent a profiltól és az A4-referenciától függ. A **Hang → A4 referencia**
mezőben 430–450 Hz között, 0,1 Hz-es lépésekben állítható. Az alapérték
440 Hz. A jelszintküszöb és a becslés megbízhatósági küszöbe külön
feltétel. Rövid bizonytalanságot legfeljebb 220 ms tartás hidal át;
túlvezérléskor eltűnik a mért hang, és friss, tiszta mérési ablak után tér vissza.

Részletek: [architektúra](docs/ARCHITECTURE.md), [ütemterv](docs/ROADMAP_HU.md),
[dokumentációs tartalomjegyzék](docs/README.md).

## Jogok és kiadás

A saját forráskód MIT-licencű. A Qt és más függőségek külön feltételei,
köztük adott esetben LGPLv3-kötelezettségek érvényesek a terjesztett binárisokra.
AP Tuner-kód, logó, grafika vagy védett név engedély nélkül nem építhető be.
Nincs garancia; a sikeres próbák nem igazolnak általános mérési pontosságot.

[Kiadási ellenőrzőlista](docs/RELEASE_CHECKLIST_HU.md) · [Hardveres tesztlap](docs/TEST_CHECKLIST_HU.md)

Tiszta fordításkor a `STRINGS_PRERELEASE` üres, a verzió `1.0.0`. Korábbi RC-hez használt buildmappában add meg a `-DSTRINGS_PRERELEASE=` kapcsolót. [Az 1.0.0 kiadási jegyzetének tervezete](docs/RELEASE_NOTES_HU.md).
