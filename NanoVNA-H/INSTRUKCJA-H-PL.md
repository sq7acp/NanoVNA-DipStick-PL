# DipStick PL Lite 1.1 dla NanoVNA-H 2,8 cala (SQ7ACP)

**Wersja dla testerów. Wgrywasz na własne ryzyko.** Program przeszedł testy w symulatorze, na prawdziwym mierniku jeszcze nie.
Tylko NanoVNA-H z ekranem 2,8 cala. Na NanoVNA-H4 jest osobny program.

## Wgrywanie z przeglądarki (najprościej)

Chrome lub Edge na komputerze: https://sq7acp.pl/dipstick/wgraj-h.html

## Wgrywanie przez dfu-util (Windows PowerShell)

1. Skopiuj plik `NanoVNA-H_DipStick-PL-Lite-1.1.dfu` do folderu `win64` z dfu-util i otwórz w nim PowerShell.
2. Wyłącz miernik. Przytrzymaj wciśnięte pokrętło i włącz go. Ekran zostaje ciemny. Podłącz USB.
3. Kopia: `.\dfu-util.exe -d 0483:df11 -a 0 -s 0x08000000:131072 -U h-kopia.bin` (plik musi mieć 131072 bajty).
4. Program: `.\dfu-util.exe -d 0483:df11 -a 0 -D NanoVNA-H_DipStick-PL-Lite-1.1.dfu`
5. Dopiero po napisie `File downloaded successfully` wyłącz miernik i włącz go zwyczajnie.

**Gdy wgrywanie stanie w połowie, NIE WYŁĄCZAJ miernika.** Odłącz kabel, podłącz go jeszcze raz, najlepiej przez hub USB, i powtórz krok 4.

Powrót: `.\dfu-util.exe -d 0483:df11 -a 0 -s 0x08000000:leave -D h-kopia.bin`

## Co jest w środku

Test anteny, Strojenie (pokazuje też L, C i Q), Wykres SWR, Wykres Smitha, Przegląd KF, Pomiar kabla (długość, zwarcie, straty),
Test kabla (Z0 i VF), 13 kalkulatorów, 17 kabli (z RF-7), własny zakres, pasma europejskie, logo startowe.

Nie ma: karty SD i zrzutów ekranu, pomiarów przez PORT 2, kwarców i testu balunów. Układ ma za mało pamięci.

## Kompilacja

`make TARGET=F072 SMITH=1`

Na podstawie DipStick Lite 0.18 (Dude Tested and Friends), NanoVNA-D (DiSlord) i NanoVNA (edy555). Licencja GPL v3.
