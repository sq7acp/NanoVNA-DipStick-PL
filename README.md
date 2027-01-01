# NanoVNA DipStick PL – SQ7ACP

Polska edycja programu DipStick do analizatorów NanoVNA. Trzymasz miernik w ręku, wybierasz pasmo i widzisz jedną dużą liczbę: SWR. Pod nią podpowiedź: **skróć**, **wydłuż** albo **zostaw**.

**Najprościej wgrasz go z przeglądarki:** [sq7acp.pl/dipstick](https://sq7acp.pl/dipstick/) (Chrome lub Edge na komputerze).

![Ekrany DipStick PL na NanoVNA-H4](obrazki/kolaz-h4.png)

## Który program do którego miernika?

| Miernik | Program | Kod |
|---|---|---|
| **NanoVNA-H4**, 4 cale (STM32F303) | DipStick PL 1.3 | [NanoVNA-H4](NanoVNA-H4) |
| **NanoVNA-H**, 2,8 cala (STM32F072) | DipStick Lite PL 1.1 | [NanoVNA-H](NanoVNA-H) |
| **SAA-2N / NanoVNA V2_2**, 4 cale | Program Huberta SP6TKN | [repozytorium Huberta](https://github.com/SP6TKN/NanoVNA-DipStick-PL) |

Pliki do wgrania i podręczniki PDF są w dziale [Releases](../../releases). Pliku dla jednego modelu nie wgrywaj na inny.

## Co potrafi

- Test anteny, skan wszystkich pasm i strojenie na żywo.
- Wykresy SWR, Smitha i R + jX.
- Kable: długość, straty i lista przewodów ze współczynnikiem skrócenia, także RF-7.
- Kalkulatory krótkofalarskie: dipol, skrócony endfed, pętla, trap, cewka, toroid i inne.
- Tylko NanoVNA-H4: filtry, dławiki, baluny i transformatory do endfeda, kwarce z filtrem drabinkowym, miernik L/C i zrzuty ekranu na kartę.

![Ekrany DipStick Lite PL na NanoVNA-H](obrazki/podglad-h.png)

## Zanim wgrasz

> **Wgrywasz na własne ryzyko.** Program jest darmowy i nie ma żadnej gwarancji. Autorzy nie odpowiadają za uszkodzenie miernika, utratę danych ani błędne pomiary.

1. **Zrób kopię.** Program zajmuje miejsce fabrycznej kalibracji. Bez kopii tracisz ją na zawsze.
2. **Nie odłączaj kabla**, dopóki trwa wgrywanie.
3. **Ustaw układ generatora**, a dopiero potem zrób kalibrację: OPEN, SHORT, LOAD, THRU.
4. **Nigdy nie nadawaj** do podłączonego miernika.

| Naklejka na H4 | Układ generatora |
|---|---|
| 4.3_MS, 4.4_MS | MS5351 |
| 4.4_ZK | SWC5351 |
| bez dopisku, starsze | Si5351 |

Instrukcje krok po kroku: [NanoVNA-H4](NanoVNA-H4/INSTRUKCJA-PL.md), [NanoVNA-H](NanoVNA-H/INSTRUKCJA-H-PL.md).

## Co jest w tym repozytorium

| Folder | Zawartość |
|---|---|
| `NanoVNA-H4` | pełny kod DipStick PL 1.3, kompilacja: `make TARGET=F303` |
| `NanoVNA-H` | pełny kod DipStick Lite PL 1.1, kompilacja: `make TARGET=F072 SMITH=1` |
| `strona` | strona sq7acp.pl/dipstick z wgrywaniem z przeglądarki, bez plików do pobrania |

## Autorzy i licencja

To nieoficjalna, zmieniona wersja. Powstała na bazie:

- [DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick), Dude Tested and Friends,
- [NanoVNA-D](https://github.com/DiSlord/NanoVNA-D), DiSlord,
- [NanoVNA](https://github.com/ttrftech/NanoVNA), edy555.

Zmiany i polska edycja: **SQ7ACP**, grudzień 2026. Pytania o tę wersję kieruj do mnie, nie do autora oryginału. Całość na licencji [GNU GPL v3](LICENSE). Czcionka na stronie: Atkinson Hyperlegible, Braille Institute.

[sq7acp.pl](https://sq7acp.pl) · [Facebook](https://www.facebook.com/SQ7ACP) · [YouTube](https://www.youtube.com/@SQ7ACP) · [Postaw kawę](https://buycoffee.to/sq7acp)

73 de SQ7ACP
