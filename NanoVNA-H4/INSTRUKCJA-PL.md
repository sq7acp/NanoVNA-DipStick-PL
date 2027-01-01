# NanoVNA DipStick PL – SQ7ACP, wersja PL 1.3

Nieoficjalna polska edycja programu DipStick (Dude Tested and Friends, wersja DT-2.01).
Licencja GPL v3 lub nowsza, jak oryginał. **Tylko NanoVNA-H4 z ekranem 4 cale.**
Na NanoVNA-H (2,8 cala) ten plik nie zadziała.

Wersja 1.0 działa na prawdziwym NanoVNA-H4 (4.3_MS). Nowości od 1.1 były sprawdzone tylko w symulatorze. Wgrywasz go na własną odpowiedzialność.
Złego wgrania nie trzeba się bać: tryb aktualizacji (DFU) jest w układzie na stałe i kopię zawsze da się przywrócić.

## Nowości w 1.3

- **Logo SQ7ACP** przez 2 sekundy po włączeniu. Rysuje je `dt_splash_build` w `vna_modules/dt_pl_screens.c`.
- Kilka nagłówków słownych (np. "Brak anteny") ma mniejszą czcionkę, żeby zrobić miejsce na logo. Wyniki pomiarów są tak samo duże.

## Nowości w 1.2

- **Zrzuty ekranu na kartę SD:** dotknij żółtego **DT** w lewym górnym rogu ekranu. Po chwili na górze pojawi się nazwa pliku, np. `EKRAN001.BMP`. Pliki są na karcie w folderze `DIPSTICK`. Karta musi być sformatowana jako FAT32.
- **Endfed z cewką** w Kalkulatorach: wpisz najniższe pasmo i indukcyjność cewki, a program poda drut do cewki i drut za cewką. Typowo 110 uH na 80m i 34 uH na 40m. To punkt startowy: zostaw zapas drutu, najpierw stroisz wyższe pasma, potem najniższe końcówką.

## Nowości w 1.1

- **Kabel RF-7** na końcu listy kabli.
- **Dobieracz kwarców:** Kwarce > POMIAR > DODAJ dla każdego kwarcu (do 24), potem LISTA > FILTR. Program wybiera kwarce o najmniejszym rozrzucie fs i podaje kondensatory, rezystancję na końcach, środek i straty filtra.
- **Dopasowanie LC:** Kalkulatory > Dopasowanie LC. Częstotliwość, R i X bierze z ostatniego Testu anteny albo z klawiatury. INNY pokazuje kolejny układ.
- Podpowiedzi: balun na końcu kabla, straty dużo większe niż w katalogu, filtr mierzony na innym paśmie.

**Masz już PL 1.0, 1.1 lub 1.2?** Wystarczy punkt 6, kroki 2, 3, 4, 6 i 7. Kalibracje i ustawienia zostają.

### Filtr drabinkowy: jak łączyć

`wejście - C - X1 - X2 - ... - Xn - C - wyjście`, a z każdego połączenia między kwarcami kondensator C do masy.
Wszystkie C są równe. Obie strony muszą widzieć podaną rezystancję R, zwykle przez transformator.
To obliczenia przybliżone: przy wielu kwarcach albo dużym Rs pasmo wyjdzie węższe. Gotowy filtr zmierz w Teście filtra.
Lista kwarców znika po wyłączeniu miernika, więc zapisz numery na obudowach.

## 1. Zanim zaczniesz

- Naładuj miernik i użyj kabla USB, który przesyła dane.
- **Zrób kopię (krok 3).** Ten program zajmuje miejsce fabrycznej kalibracji. Bez kopii tracisz ją na zawsze.
- Po wgraniu skalibruj miernik od nowa: Menu > Kalibracja. Kalibracje zrobione w DipStick DT-1.x i DT-2.x zostają.

## 2. Program w Windows

1. Pobierz **STM32CubeProgrammer** ze strony st.com (darmowy) i zainstaluj.
2. Wprowadź miernik w tryb DFU: wyłącz go, **przytrzymaj wciśnięte pokrętło** i włącz. Ekran zostaje ciemny. Tak ma być.
3. Podłącz miernik kablem USB i uruchom STM32CubeProgrammer.
4. Po prawej wybierz **USB**, odśwież port i naciśnij **Connect**. Zielone kółko oznacza połączenie.
5. Sprawdź **Target information > NVM size** (na dole po prawej):
   - **256 KB**: idź do kroku 3.
   - **128 KB**: użyj dfu-util (punkt 6). CubeProgrammer nie wgra tu całego programu.

## 3. Kopia zapasowa

1. Zakładka **Memory & File editing > Device memory**.
2. Address: `0x08000000`, Size: `0x40000`, naciśnij **Read**.
3. Strzałka obok Read > **Save as** > `h4-kopia.bin`.
4. Sprawdź w folderze, że plik ma **262 144 bajty** (256 KB). Jeśli nie, przerwij i zrób kopię ponownie.

## 4. Wgranie

1. Zakładka **Erasing & Programming**.
2. File path: `NanoVNA-H4_DipStick-PL-1.3.hex`. Adresu nie wpisuj, jest w pliku.
3. **Nie zaznaczaj "Full chip erase"** i nie zmieniaj **Option bytes**.
4. Zaznacz **Verify programming** i naciśnij **Start Programming**.
5. Gdy pojawi się komunikat o udanym wgraniu, naciśnij **Disconnect**, wyłącz i włącz miernik.

## 5. Po wgraniu

1. Ustawienia > O programie: ma być "DipStick PL" i "PL 1.3".
2. Ustawienia > Układ generatora: zwykle **MS5351**, a wersja 4.4_ZK (naklejka z tyłu) ma **SWC5351**.
3. Kalibracja > Całe KF: OPEN, SHORT, LOAD, a potem THRU (kabel między portami). THRU jest potrzebny do filtrów, dławików i strat transformatorów.
4. To samo dla VHF / UHF.

## 6. Druga metoda: dfu-util w Windows (działa na każdym H4)

1. Pobierz dfu-util 0.11 z dfu-util.sourceforge.net i rozpakuj programem 7-Zip.
2. Skopiuj plik `NanoVNA-H4_DipStick-PL-1.3.dfu` do folderu `win64`.
3. W Eksploratorze otwórz `win64`, kliknij pasek adresu, wpisz `powershell` i naciśnij Enter.
4. Miernik w trybie DFU, potem w PowerShell: `.\dfu-util -l`. Ma się pojawić `[0483:df11]`.
   Jeśli nie, zainstaluj programem Zadig sterownik WinUSB dla "STM32 BOOTLOADER".
5. Kopia: `.\dfu-util -d 0483:df11 -a 0 -s 0x08000000:262144 -U h4-kopia.bin`. Plik ma mieć 262 144 bajty.
6. Wgranie: `.\dfu-util -d 0483:df11 -a 0 -D NanoVNA-H4_DipStick-PL-1.3.dfu`. Na końcu: `Done parsing DfuSe file`.
7. Wyłącz i włącz miernik.

## 7. Powrót do poprzedniego programu

Tryb DFU, a potem w STM32CubeProgrammer wgraj `h4-kopia.bin`, tym razem **z adresem `0x08000000`**.
W dfu-util: `.\dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D h4-kopia.bin`. Kopia przywraca też fabryczną kalibrację.

## 8. Kompilacja na Debianie

Polecenia wpisuj w oknie PuTTY połączonym z Debianem, po kolei. Sprawdzone z kompilatorem arm-none-eabi-gcc 13.2.

1. Narzędzia: `sudo apt install gcc-arm-none-eabi libnewlib-arm-none-eabi make python3 unzip`
2. Wgraj na Debiana plik `DipStick-PL-1.3-zrodla.zip` (np. programem WinSCP) do katalogu domowego.
3. `unzip DipStick-PL-1.3-zrodla.zip`
4. `cd DipStick-PL`
5. `make TARGET=F303`. Na końcu ma być `Done`.
6. Gotowe pliki: `build/H4.hex` i `build/H4.bin` (ten drugi wgrywa się z adresem 0x08000000).

Plik .dfu: `python3 tools/dfuse_pack.py build/H4.dfu 0x08000000:build/H4.bin`

Gdy linker zgłosi "region flash0 overflowed", inny kompilator zrobił większy program: użyj wersji 13.2.

## 9. Co zmieniono względem DT-2.01

- Polskie ekrany i pomoc, polskie litery w czcionkach. Polecenia przez USB zostały po angielsku, bo korzystają z nich programy na PC.
- Region ITU 1 i metry na start. Zamiast MURS i GMRS są PMR446 i 4m.
- 17 kabli z VF, impedancją i tłumieniem katalogowym.
- Nowe: Miernik L / C z wykresami, Kwarce z dobieraczem do filtra drabinkowego, Baluny i endfed, Kalkulatory, słupki w Teście dławika, środek i dobroć filtra.
- Układ jednoczęściowy (`DT_SINGLE_PART=1`) jest domyślny. Wolne zostało ok. 1,5 KB.

Gdzie co jest: `vna_modules/dt_pl_ui.c` (nowe ekrany i obliczenia), `vna_modules/dt_pl_screens.c` (ich rysowanie),
`vna_modules/dt_ui.c` (menu, lista kabli `dt_coax`, pomoc), `tools/dtfont.py` (czcionki).

Tłumienie kabli to wzór `k1 * pierwiastek(f) + k2 * f` dopasowany do tabel. LMR, H-155, H-2000, Aircell, Ecoflex i Cellflex
sprawdzono z tabelami. RF-7: VF 0.84 ze speckable.pl, tłumienie z wasserman.eu. RG-8X, RG-174, RG-316, RG-6, RG-59 i CNT-400 to wartości typowe, a kable RG różnych firm wyraźnie się różnią.

## 10. Symulator (dla chętnych)

W `tools/sim`:
`mkdir -p out; gcc -O1 -w -DDT_SIM_PL -fexec-charset=ISO-8859-2 -I../.. -I../../vna_modules -o dt_sim dt_sim.c ../../vna_modules/dt_screens.c ../../vna_modules/dt_gfx.c ../../vna_modules/dt_fonts.c -lm; ./dt_sim`
Zrzuty wszystkich ekranów trafiają do `out`. Z `-DDT_SIM_US` zamiast `-DDT_SIM_PL` działają testy autora oryginału.
