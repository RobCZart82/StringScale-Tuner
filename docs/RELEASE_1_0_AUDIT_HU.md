# Az 1.0.0 stabil kiadás előtti audit

A 169-es build után az FFmpeg és a Microsoft futtatókönyvtárak kikerültek a csomagból. Az új natív hangbemenetet és a Windows előfeltételét külön kell tesztelni.

## Az 1.0.0 mérései a d003514 forrásállapoton

A tiszta macOS-fordításon Qt 6.11.2 mellett hat CTest és 14 Python-teszt sikerült. A három grafikus felület nélküli teszt AddressSanitizer és UndefinedBehaviorSanitizer mellett is lefutott. A CI Qt 6.8.3-at használ a csomagoláshoz.

A helyi mérés nyolc profil 46 húrcélját vizsgálta 12 kHz-en, 4096 mintával. A 430, 440 és 450 Hz-es A4 értékeket −40, −25, 0, +25 és +40 cent eltéréssel, szinuszos, felharmonikus és lecsengő felharmonikus jellel próbáltuk. Mind a 2070 becslés a várt húrt választotta. A legnagyobb abszolút hiba kerekítve 0,558 cent. A detektor számítási idejének mediánja 1,74 ms, 95. percentilise 2,67 ms volt a tesztgépen. A bemenet pufferelése és a kijelzés késése ebben nem szerepel.

## Kiadás előtti állapot

A tiszta build verziója 1.0.0. A [157-es tesztlap](RC_157_ACCEPTANCE_HU.md) mindkét platformon sikeres telepítést és működést rögzít. A 157-es build után az alkalmazáskódban az ikonkezelés változott. A részletes hardveres próbák, a függőségek végleges ellenőrzése és a címkézett csomagok hitelesítése még nyitott. Az alábbi korábbi audit történeti adatokat tartalmaz.

A 2026-11-30-i ismételt audit megállapításai és javításai a [fejlesztési naplóban](DEVELOPMENT_LOG_HU.md#2026-11-30--ismételt-audit-és-javítások-az-100-előtt) szerepelnek.


## A korábbi auditjavítások állapota

A1–A6 javítása a `main` ágon van, regressziós tesztjeik sikeresek. A #34 PR
eszközfüggetlen PCM-formátum- és csatornaelrendezés-lefedést ad; Windows,
macOS, Linux és Qt 6.5 ellenőrzése sikeres, a PR a főágba olvadt. Az [ismételt audit](REPOSITORY_REVIEW_2026_11_08.md) A6-ként rögzítette,
hogy tartósan zárt kapunál túlcsordulhat az elemzési minták számlálója.
Az alábbi eredeti reprodukciók a #31 előtti forrásállapothoz tartoznak.


Dátum 2026-11-08. Ellenőrzött főág
`d50d0d844379459903d1b1fcdd3c0e21473e1c0b`.
[Részletes angol jelentés és elfogadási lista](RELEASE_1_0_AUDIT.md).

A következő tervezett kiadás **1.0.0 stabil**. A jelenleg publikált verzió
0.2.0-alpha.1. Az 1.0.0 verzióra állítás a végleges jelölt előkészítéséhez tartozik.

## Reprodukált hibák

| Jel | Súly | Eredmény és szükséges javítás |
| --- | --- | --- |
| A1 | Magas | 48 kHz-es bemeneten a 11 917,593111 Hz-es szinuszból a teljes capture út 82,4079 Hz-et, azaz E2-t jelez. A 12 kHz-re ritkítás előtti egypólusú szűrő nem nyomja el eléggé a visszahajló összetevőket. Megfelelő szűrés és újramintavételezés kell, célzott regressziós tesztekkel. |
| A2 | Közepes | D3 után 65 ms-onként 16 hangminta érkezése mellett a régi kijelzés 520 ms után is él. A kevés új elemzési mintánál történő korai visszatérés kihagyja a 220 ms-os lejárat ellenőrzését. Minden feldolgozási ágon ellenőrizni kell a mért érték korát. |
| A3 | Közepes | A mentett numerikus beállítások NaN értéke átjut a toDouble és clamp kezelésen. Hibás szöveges A4-adatnál a program 440 helyett 430-at állít vissza. Konverzió-, végesség- és tartományellenőrzés, valamint sérült beállításokra indítási teszt kell. |
| A4 | Alacsony | A pontosan 700 Hz-es tiszta hang kiesik a megadott 25–700 Hz tartomány felső szélén. A becslés interpolációs túllövése miatt végponti szabály és teszt kell. |
| A5 | Közepes megerősítés | A csomagellenőrző összeveti a symlink célját a leltárral, de nem ellenőrzi, hogy a cél a csomagon belül marad-e. A macOS framework-linkek megtartása mellett ki kell zárni a kifelé mutató célokat és láncokat. Külső támadással kihasználható esetet ez az audit nem igazolt. |

A1 szintetikus magas hanggal, A2 szimuláltan lelassult adatérkezéssel,
A3 sérült vagy külsőleg módosított beállítással jelentkezik. A szokásos
gitárhasználatban való előfordulási gyakoriságuk külön vizsgálandó.

## Eredeti auditállapot ellenőrzései

A teljes alkalmazás AppleClang 21 és Qt 6.11.2 mellett lefordult. A négy
CTest és a kilenc Python-teszt sikeres, a Python-források szintaxisa érvényes.
A dokumentáció helyi fájlhivatkozásai működnek. Öt mintavételi frekvencián
(12/22,05/44,1/48/96 kHz) a tiszta B0/E2/E4 jelek legnagyobb mért eltérése
körülbelül 0,45 cent volt. Ez 15 szintetikus eset eredménye.

Új windowsos futtatás, valódi hangszeres mérés, teljesítményprofilozás,
sanitizer/fuzz-vizsgálat és telepítőfrissítési próba nem történt ebben az
auditban. Az ideiglenes mérőkód kikerült a munkapéldányból. A PDF-eket az
előző dokumentációs munka vizsgálta, az 1.0.0 jelölthöz frissíteni kell őket.

## Utólagos ellenőrzés – 2026-11-08

A #31 és #33 PR helyi Release capture/csomagtesztjei, valamint kötelező GitHub
ellenőrzései sikeresek. A #34 PR 108 szintetikus hangmagasság-esetet ad UInt8,
Int16, Int32 és Float PCM-re, 44,1/48/96 kHz-en, mono/sztereó/hatcsatornás
elrendezésben. Darabolást, csatornaizolációt, jelszintmérést, telítést és hibás
Float mintát is ellenőriz. Legújabb GitHub-futása sikeres Linux, macOS és
Windows Core DSP-n, macOS ARM64 és Windows x64 asztali builden, valamint Qt
6.5-kompatibilitásban. A helyi környezetben nincs Qt; az új Qt capture tesztet
ezért a CI fordította és futtatta.

A szintetikus teszt nem helyettesíti a valódi eszközpróbát. Minden hirdetett
hangolás valódi hangszeres pontossága, indítási/engedélyezési hibák és
helyreállítás, késleltetés/terhelés, tiszta rendszeren frissítés/eltávolítás,
stabil verzióadatok és végleges csomag-/függőség-ellenőrzés még nyitott.

## Az 1.0.0-ig szükséges munka

1. [x] A1–A6 javítása, A4 végponti szabálya és célzott regressziós tesztjei.
2. Valódi gitár/basszus próbák minden hirdetett profilra, külön B0/E1, hét húros
   gitár, zaj, gyenge alaphang, húr- és oktávváltás. Előre rögzített pontossági
   és beállásiidő-kritériumok szükségesek.
3. [x] Eszközfüggetlen Float/Int16/Int32/UInt8 teszt 44,1/48/96 kHz-en,
   csatornaizolációval és darabolt PCM-keretekkel.
   [ ] Eszköz kihúzása/visszadugása, sikertelen indítás, mikrofonengedély
   megtagadása és visszaengedélyezése Windows és macOS hardveren.
4. Késleltetés és GUI-terhelés mérése. A jelenlegi ablak 341 ms hangot tartalmaz,
   az elemzés a GUI szálán fut. Mért szükség esetén külön feldolgozószál kell.
5. Alpha → 1.0 frissítés, újratelepítés, beállításmegőrzés és eltávolítás
   tiszta rendszereken, a támogatási mátrix rögzítésével.
6. Ellenőrizd a sérült beállítások helyreállítását és a Hang menüben elérhető A4-referenciát (430–450 Hz, alapérték 440 Hz).
7. Egységes verzió-/kiadási csatorna, stable buildadatok, pontos tag és csomagazonosság.
8. Függőség-karbantartás áttekintése, végleges bináris-/forrás-/licencazonosság.
9. Angol és magyar kézikönyv, README, kiadási jegyzet és állapot frissítése.
10. A végleges taghez tartozó CI és telepítők ellenőrzése, stabil GitHub Release.

Az aláírás és notarizáció telepítési termékdöntés. A VST3, Intel Mac,
Windows ARM, Linux-telepítő és kézi célhúrválasztás külön mérföldkőként kezelhető.
A történeti alpha-naplókat és a már kiadott taget meg kell őrizni.

## Függőségek karbantartása

Korábbi megállapítás a 169-es buildig. Az FFmpeg-alapverzió 7.1 volt. Az 1.0.0 előtt a köztes biztonsági
javításokat a pontosan csomagolt konfigurációval és a Qt támogatott FFmpeg-
buildjével kell összevetni, majd dönteni kell a Qt/FFmpeg frissítésről.
Frissítés esetén új bináris-, forrás-, hash- és licencellenőrzés szükséges.
A program QAudioSource PCM-bemenetet használ, médiafájl- vagy URL-dekódert
nem kínál. A felsorolt upstream hibák alkalmazáson keresztüli elérhetőségét
ez az audit nem igazolta. [FFmpeg kiadások](https://ffmpeg.org/download.html),
[biztonsági javítások](https://ffmpeg.org/security.html).


## Első javítási kör

A1–A3 javítása elkészült. Nyolcadrendű Butterworth-szűrő előzi meg a ritkítást,
a kevés hangadatnál is lejár a régi kijelzés, a mentett számértékek pedig
konverzió- és végességellenőrzést kapnak. A regressziós tesztek a korábban
hibázó eseteket, valamint öt mintavételen a B0/E2/E4 megtartását ellenőrzik.
A négy helyi CTest sikeres volt Qt 6.11.2 mellett. A4 és A5 ekkor még nyitott volt; a második kör lezárta őket,
a valódi hangszeres és teljesítménymérések az 1.0.0 elfogadási feltételei.


## Második javítási kör

A4 a kért tartomány szélein 5 cent becslési tűrést kap, a kijelzett érték
a határra korlátozott. A keresés a határon túl is vizsgál periódusokat,
hogy a valóban kívül eső hangot el tudja utasítani. A5 közös csomagútvonal-
és linkellenőrzést kap az archiválás, ZIP-ellenőrzés és stage-másolás előtt.
A6 számlálója 120 elemzési mintánál telítődik, zárt kapunál is.
A korábbi A1–A3 és az új A4–A6 regressziói sikeresek a helyi Release buildben.
A valódi hangszeres és kiadási elfogadási feladatok továbbra is szükségesek.
