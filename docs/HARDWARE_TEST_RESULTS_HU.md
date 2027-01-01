# Hardveres visszajelzések

## Ikoncsere utáni visszajelzés

A 164-es build linkjeinek elküldése után Robert megerősítette a működést és az ikon megjelenését. A pontos buildszámot és a rendszert külön nem adta meg. Ez a visszajelzés nem zárja le a 157-es tesztlap további próbáit.

## 1.0.0-rc.1 – 157-es build

Robert visszajelzése szerint a 157-es build telepítője és a hangoló is jól működött Windows x64-en és macOS Apple Siliconon.
A [jegyzőkönyvben](RC_157_ACCEPTANCE_HU.md) a telepítés és az indítás sikeres.
Az operációs rendszerek pontos verziójáról, a hangkártyákról és a mérési eredményekről nem érkezett külön adat.

## A korábbi próbák forrása

Forrás: Robert saját, ebben a fejlesztési beszélgetésben közölt próbái.
Ezek felhasználói teszteredmények, nem laboratóriumi pontosságmérés.

## 2026-11-04 – konfigurációk

| Rendszer | Bemenet | Azonosított próba |
| --- | --- | --- |
| Mac mini M1 / macOS | SSL 2+ | Villogásjavítást tartalmazó helyi alpha; a pontos macOS-verzió nincs megadva |
| Windows 10 laptop / x64 csomag | Behringer UCG-102 Guitar Link | 0.2.0-alpha.1, GitHub build 41 |

A Mac próba forrása a helyi csomag manifestje szerint f16a0f5;
a Windows build41 a vele azonos alkalmazáskódot tartalmazó PR merge-forrásból
készült. Az új antracit téma és sík chevron későbbi módosítás: ezek képeit és
HU/EN témaváltását automatikusan ellenőrizzük, az új grafika hardveres elfogadása
nincs külön visszaigazolva.

## Eredmények

| Próba | Eredmény | Bizonyíték / hatókör |
| --- | --- | --- |
| Korábbi villogás az SSL 2+ bemeneten | OK | Robert szerint a javított változat jól működik |
| E2, A2, D3, G3, B3, E4 standard húrok | OK mindkét konfiguráción | Mind a hat megfelelő hangmagasságban felismerve |
| Külső hangolókkal összevetés | OK | Robert külön hangolókészüléket és csíptetős hangolót is figyelt; kijelzésük egyezett az appéval |
| Mind a hat húr ±25, ±30, ±40 cent eltéréssel | OK mindkét konfiguráción | Robert kifejezetten mindkét interfészt és rendszert megerősítette |
| D3 húr lehangolva C3-ra | OK | C3 mért hang, 4. húr / D3 cél, túl mély és több mint 50 cent; a próba rendszere külön nincs megadva |
| Hathúros Drop D | OK | Robert visszajelzése; platformonkénti bontás nincs megadva |
| Szándékos oktáveltérés, interfész kihúzás/visszadugás, csatornaváltás és beállítások megőrzése | OK felhasználói összefoglaló szerint | Robert a hátralévő működési próbák teljesítését megerősítette; részletes mérési jegyzőkönyv nincs |
| Nyelvváltás és világos/sötét téma | OK macOS és Windows | Robert mindkét platformra külön megerősítette |

## Nem igazolt általánosítások

Basszus, hét húros gitár, a többi alternatív hangolás, más interfészek,
operációsrendszer-minimumok és hosszú távú terhelés nincsenek ezzel igazolva.
A mikrofonengedély kifejezett megtagadásának kezelése, szélsőséges jelszintek,
minden felharmonikusviszony és kijelzőnagyítás sem kapott külön visszaigazolást.
Az automatizált DSP-tesztek ezeket a hardveres próbákat nem helyettesítik.

## 2026-11-06 – visszajelzés a túlvezérlési javítás után

Robert macOS-en és Windowson is sikeres működésről számolt be. Ehhez a
próbához nem közölt buildazonosítót, rendszerverziót vagy eszközlistát.
A fenti, november 4-i táblázat az akkori, külön azonosított próbákat rögzíti.


## 2026-11-07 – a publikált build telepítési és működési próbája

Robert a közzétett v0.2.0-alpha.1 kiadást próbálta ki. A release a 84-es
Desktop preview build EXE/PKG telepítőit tartalmazza, forráscommitja
`4932abdd12c11545d92dd12ba3ab7b02e087cfca`.

| Rendszer | Telepítő | Alkalmazás |
| --- | --- | --- |
| Windows 10 / Intel | Robert visszajelzése szerint jól működik | Jól működik |
| macOS Tahoe / Apple M1 | Robert visszajelzése szerint jól működik | Jól működik |

Telepítéskor mindkét platformon felmerültek az aláírás nélküli szoftverhez
kapcsolódó jóváhagyási lépések. A visszajelzés a telepítést és az alkalmazás
általános működését erősíti meg. A pontos OS-build, hangbemeneti eszköz,
kipróbált profilok és külön pontosságmérés ehhez a próbához nincsenek megadva.

[Publikált kiadás](https://github.com/RobCZart82/StringScale-Tuner/releases/tag/v0.2.0-alpha.1)

## 2026-11-23 – 1.0.0-rc.1, 113-as build

Robert visszajelzése szerint a telepítő és az alkalmazás is működött
Windows x64-en és macOS Apple Siliconon. A csomagok a [113-as Desktop preview
futásból](https://github.com/RobCZart82/StringScale-Tuner/actions/runs/44959398209)
származnak. A PR build forráscommitja: `7d04747a19e7acca29fa56f0b11f21825a3cf542`.

A pontos OS-verziókat és a részletes próbaeredményeket ez a visszajelzés nem
tartalmazza. Az alpháról frissítés, a beállítások megőrzése, a bemenet
visszacsatlakoztatása és a hangolási pontosság külön igazolandó.

## 2026-11-26 – újabb kiadásjelölt próba

Robert a legfrissebb buildet macOS-en és Windowson is kipróbálta.
A pontos buildszámot és a részletes eredményeket nem adta meg.

## 2026-12-01 – Windows és macOS telepítési próba

Robert visszajelzése szerint a telepítő és a program mindkét platformon működött.
A buildszám és az egyes hardveres elfogadási esetek eredménye nincs megadva.
