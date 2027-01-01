// DipStick PL: kalkulatory dla NanoVNA-H 2,8 cala. Te same wzory co w wersji dla H4 (dt_pl_ui.c).
enum { C_DIPOL, C_GP, C_EFHW, C_EFCOIL, C_LOOP, C_STUB, C_LOSS, C_LC, C_TRAP, C_BALUN, C_COIL, C_TOROID, C_MATCH, C_COUNT };
typedef struct { const char *name, *title, *in[3]; float def[3]; const char *out[3], *note; } l_calc_t;
#define L_F_MHZ "Częstotliwość, MHz"
#define L_SKR   "Skrócenie K"
static const l_calc_t l_calcs[C_COUNT] = {
  {"Dipol", "DIPOL", {L_F_MHZ, L_SKR}, {7.1f, 0.95f}, {"Jedno ramię", "Cała antena"},
   "Zostaw zapas i skróć według Testu anteny."},
  {"GP (pionowa)", "ANTENA GP", {L_F_MHZ, L_SKR}, {14.1f, 0.95f}, {"Promiennik", "Przeciwwaga"},
   "Przeciwwagi: 3 lub 4, opuszczone o ok. 45 stopni."},
  {"EFHW (endfed)", "ENDFED EFHW", {L_F_MHZ, L_SKR}, {3.6f, 0.95f}, {"Długość drutu", "Przeciwwaga"},
   "Najniższe pasmo. Transformator 49:1 lub 64:1."},
  {"Endfed z cewką", "ENDFED Z CEWKĄ", {L_F_MHZ, "Cewka, uH", L_SKR}, {3.6f, 110, 0.95f}, {"Drut do cewki", "Drut za cewką", "Razem"},
   "Najniższe pasmo. Cewka: 110 uH na 80m, 34 uH na 40m. Najpierw stroisz wyższe pasma drutem do cewki, potem najniższe końcówką."},
  {"Pętla", "PĘTLA CAŁOFALOWA", {L_F_MHZ}, {7.1f}, {"Obwód", "Bok kwadratu", "Bok trójkąta"},
   "Impedancja ok. 100 " OHM ": dopasuj odcinkiem 75 " OHM " o długości ćwierć fali."},
  {"Odcinek kabla", "ODCINEK KABLA", {L_F_MHZ, "VF kabla"}, {7.1f, 0.66f}, {"Ćwierć fali", "Pół fali"},
   "Pół fali powtarza impedancję, ćwierć fali ją transformuje."},
  {"Straty kabla", "STRATY KABLA", {"Kabel", L_F_MHZ, "Długość, m"}, {0, 14.2f, 20}, {"Na 100 m, dB", "Cały kabel, dB", "Moc na końcu, %"},
   "Dane katalogowe przy SWR 1. Wyższy SWR zwiększa straty."},
  {"Obwód LC", "OBWÓD LC", {"L, uH", "C, pF"}, {5, 100}, {"Rezonans, MHz", "Reaktancja, " OHM},
   "Tak samo szeregowo i równolegle."},
  {"Trap", "TRAP", {L_F_MHZ, "L, uH"}, {7.1f, 5}, {"C, pF", "Reaktancja, " OHM},
   "Kondensator musi wytrzymać wysokie napięcie."},
  {"Balun", "PRZEKŁADNIA BALUNA", {"Z wejścia, " OHM, "Z wyjścia, " OHM, "Zwoje wejścia"}, {50, 2450, 2}, {"Impedancji, 1 do", "Zwojów, 1 do", "Zwoje wyjścia"},
   "Przekładnia impedancji to kwadrat przekładni zwojów."},
  {"Cewka", "CEWKA POWIETRZNA", {"Średnica, mm", "Długość, mm", "Zwoje"}, {40, 50, 20}, {"L, uH"},
   "Jedna warstwa. Średnica do środka drutu. Wzór Wheelera."},
  {"Toroid", "CEWKA NA TOROIDZIE", {"AL rdzenia, nH", "Zwoje", L_F_MHZ}, {5.7f, 20, 7.1f}, {"L, uH", "Reaktancja, " OHM},
   "AL jest w karcie rdzenia. Każde przejście przez otwór to zwój."},
  {"Dopasowanie LC", "DOPASOWANIE LC", {L_F_MHZ, "R anteny, " OHM, "X anteny, " OHM}, {7.1f, 100, 0}, {"Szeregowo", "Równolegle", "Równoległy przy"},
   "Do 50 " OHM ". Dane wpisują się z Testu anteny. INNY: następny układ."},
};
#define L_CF_Y 22                                  // formularz: pierwszy wiersz i wysokosc wierszy
#define L_CF_H 28
static int l_calc_ins(int c) { int n = 0; while (n < 3 && l_calcs[c].in[n]) n++; return n; }
static const char *l_calc_label(int i) { return l_calcs[i].name; }
