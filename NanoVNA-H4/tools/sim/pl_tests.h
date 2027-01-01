// DipStick PL: modele elementow i testy ekranow dodanych w polskiej edycji.
// Budowanie: patrz INSTRUKCJA-PL.md, "Symulator".
static double pl_L = 5e-6, pl_R = 1.5, pl_Cp = 4e-12, pl_C = 0;            // cewka z pojemnoscia wlasna; pl_C > 0: kondensator
static double xt_fs = 8.0012e6, xt_l = 12e-3, xt_r = 14, xt_c0 = 4.2e-12;  // kwarc
static double tr_n = 49, tr_lm = 12e-6, tr_rc = 600, tr_ll = 0.05e-6, tr_rl = 2450;   // transformator, strona 50 omow
static double complex xf_y(double f) { double w = 2 * M_PI * f; return 1.0 / (I * w * tr_lm) + 1.0 / tr_rc + tr_n / tr_rl; }
static double complex pl_gamma(int part, double f) {
  double w = 2 * M_PI * f; double complex z;
  if (part == PART_XTAL) {
    double cm = 1 / (4 * M_PI * M_PI * xt_fs * xt_fs * xt_l);
    double complex zs = xt_r + I * (w * xt_l - 1 / (w * cm));
    z = 1.0 / (1.0 / zs + I * w * xt_c0);
  } else if (part == PART_XFMR) z = I * w * tr_ll + 1.0 / xf_y(f);
  else if (pl_C > 0) z = pl_R + I * w * 8e-9 + 1.0 / (I * w * pl_C);
  else z = 1.0 / (1.0 / (pl_R + I * w * pl_L) + I * w * pl_Cp);
  return (z - 50) / (z + 50);
}
static double complex pl_s21(double f) {                                    // rezystor tr_rl - 50 w szeregu z PORT 2
  double g2 = pow(cabs(pl_gamma(PART_XFMR, f)), 2), gl = tr_n / tr_rl;
  return sqrt((1 - g2) * gl / (gl + 1 / tr_rc) * 50 / tr_rl) * cexp(-I * f / 3e7);
}
#ifdef DT_SIM_PL
// Napisy: czy mieszcza sie na ekranie i czy nie wchodza na siebie
static struct { int x, y, w, h; char s[80]; int nog; } tx[200]; static int ntx;
int sim_nog;
void sim_text_begin(void) { ntx = 0; }
void sim_text(int x, int y, int w, int h, const char *s) { if (ntx < 200) { tx[ntx].x = x; tx[ntx].y = y; tx[ntx].w = w; tx[ntx].h = h; if (h > 80) { tx[ntx].y += 19; tx[ntx].h = 50; } tx[ntx].nog = sim_nog; snprintf(tx[ntx++].s, 80, "%s", s); } }
static void pl_check(const char *name) {
  dt_build_model(); dt_render(); check_key_labels();
  int bad = dt_gfx_overflow();
  if (bad) printf("  FAIL %s: brak miejsca na liscie rysowania\n", name);
  for (int i = 0; i < ntx; i++) {
    if (tx[i].x < 0 || tx[i].x + tx[i].w > DT_W || tx[i].y + tx[i].h > DT_H + 1) { printf("  FAIL %s: \"%s\" poza ekranem (x %d, w %d, y %d)\n", name, tx[i].s, tx[i].x, tx[i].w, tx[i].y); bad = 1; }
    if (tx[i].nog) { printf("  FAIL %s: brak litery w czcionce: \"%s\"\n", name, tx[i].s); bad = 1; }
    for (int j = i + 1; j < ntx; j++) {
      int ox = (tx[i].x + tx[i].w < tx[j].x + tx[j].w ? tx[i].x + tx[i].w : tx[j].x + tx[j].w) - (tx[i].x > tx[j].x ? tx[i].x : tx[j].x);
      int oy = (tx[i].y + tx[i].h < tx[j].y + tx[j].h ? tx[i].y + tx[i].h : tx[j].y + tx[j].h) - (tx[i].y > tx[j].y ? tx[i].y : tx[j].y);
      if (!strcmp(name, "wykres_0") || !strcmp(name, "kabel_lista")) continue;   // jak w oryginale; lista zakrywa karte celowo
      if (ox > 1 && oy > 7) { printf("  FAIL %s: \"%s\" i \"%s\" zachodza na siebie\n", name, tx[i].s, tx[j].s); bad = 1; }
    }
    if (tx[i].y >= DT_KEYS_Y) {                                             // napis na klawiszu: musi zmiescic sie w ramce
      int k = dt_key_at(&M, tx[i].x + tx[i].w / 2), a = dt_key_at(&M, tx[i].x - 2 < 0 ? 0 : tx[i].x - 2), b = dt_key_at(&M, tx[i].x + tx[i].w + 2);
      if (a != k || b != k) { printf("  FAIL %s: klawisz \"%s\" za waski\n", name, tx[i].s); bad = 1; }
    } else if (tx[i].y + tx[i].h > DT_KEYS_Y + 5) { printf("  FAIL %s: \"%s\" wchodzi na klawisze\n", name, tx[i].s); bad = 1; }
  }
  if (bad) fails++;
  shot(name);
}
static void near(const char *what, double got, double want, double pct) {
  char b[120]; snprintf(b, sizeof b, "%s: %.6g (prawda %.6g)", what, got, want);
  expect(b, fabs(got - want) <= fabs(want) * pct / 100 + 1e-12);
}
static void live(void) { loop_once(); dt_build_model(); }
static int dt_sim_pl(void) {
  char n[64];
  dt_ui_start(); shot("logo"); expect("po logo ekran rysuje sie od nowa", U.dirty); loop_once();
  expect("nowy miernik: Region 1 i metry", dt_itu == DT_ITU_R1 && (DT_CFG_FLAGS & DT_FLAG_METRES));
  pl_check("menu_start");
  dt_go(V_ADV, A_LOSS); push(); pl_check("pasma_grupy");
  thru_auto_skip = 0; cal_with(0, 0); cal_with(1, 1); thru_auto_skip = 1;
  dt_go(V_CAL_SETUP, 0); pl_check("kalibracja");
  dt_go(V_CAL_SETUP, 3); pl_check("kalibracja_wszystko");
  dt_cal_begin(0); pl_check("kal_open");
  attached = PART_LOAD; push(); pl_check("kal_short"); attached = PART_SHORT; push(); pl_check("kal_zly_element");
  dt_cal_begin(0); attached = PART_OPEN; push(); attached = PART_OPEN; push(); pl_check("kal_zly_element2");
  attached = PART_SHORT; push(); pl_check("kal_load"); attached = PART_LOAD; thru_auto_skip = 0; push(); pl_check("kal_thru");
  attached = PART_OPEN; push(); pl_check("kal_thru_cisza");
  keyl("POMIŃ"); thru_auto_skip = 1; pl_check("kal_gotowe"); attached = PART_ANTENNA;
  dt_go(V_MENU, 0);
  for (int i = 0; i < M_COUNT; i++) { U.sel = i; snprintf(n, sizeof n, "menu_%d", i); pl_check(n); }
  dt_go(V_ADV, 0);
  for (int i = 0; i < A_COUNT; i++) { U.sel = i; snprintf(n, sizeof n, "zaaw_%d", i); pl_check(n); }
  dt_go(V_SETTINGS, 0);
  for (int i = 0; i < S_COUNT; i++) { U.sel = i; if (i == 0 || i == S_GEN || i == S_RESTORE) { snprintf(n, sizeof n, "ustawienia_%d", i); pl_check(n); } }
  U.dfu_armed = 1; pl_check("ustawienia_dfu");
  dt_go(V_ABOUT, 0); pl_check("o_programie");
  for (int g = 0; g < 4; g++) { U.group = g; dt_go(V_BANDS, 0); snprintf(n, sizeof n, "pasma_%d", g); pl_check(n); }
  dt_open_band(5); live(); pl_check("test_anteny");
  res[0].fr = 14.2e6; live(); pl_check("test_anteny_skroc"); res[0].fr = 13.7e6; live(); pl_check("test_anteny_poza"); res[0].fr = 14.05e6;
  attached = PART_NOTHING; live(); pl_check("brak_anteny"); attached = PART_LOAD; live(); pl_check("plaski"); attached = PART_ANTENNA; live();
  keyl("ZAPISZ"); pl_check("zapisane"); keyl("PORÓWNAJ"); live(); pl_check("porownaj");
  dt_open_band(20); live(); pl_check("pmr446"); dt_open_band(22); live(); pl_check("4m"); dt_open_band(5); live();
  for (int c = 0; c < 3; c++) { U.chart = c; U.mk_set = 0; dt_go(V_CHART, 0); live(); snprintf(n, sizeof n, "wykres_%d", c); pl_check(n); }
  dt_go(V_MENU, M_TUNE); push(); live(); pl_check("strojenie"); keyl("CZĘST."); pl_check("klawiatura");
  dt_kp_press('9'); dt_kp_press('9'); dt_kp_press('9'); dt_kp_press('9'); dt_kp_press('9'); keyl("MHz"); pl_check("klawiatura_blad"); keyl("WRÓĆ"); keyl("MENU");
  dt_go(V_MENU, M_MULTI); push(); pl_check("skan");
  dt_go(V_CUSTOM, 0); pl_check("wlasny_zakres"); U.cu_err = 3; pl_check("wlasny_zakres_blad"); U.cu_err = 0;

  printf("Kable\n");
  dt_open_band(5); dt_go(V_CABLE, 0); pl_check("kabel_start");
  attached = PART_CABLE; keyl("KABEL"); pl_check("kabel_lista"); expect("17 kabli", M.coax_n == 17);
  tap(160, DT_KEYS_Y - 6 - 12); dt_build_model(); expect("dotyk ostatniego wiersza: RF-7", !strcmp(M.cab_coax, "RF-7") && DT_COAX_IDX == 16 && !dt_vf_on()); pl_check("kabel_rf7");
  near("RF-7 @100", dt_coax_att(16, 100), 6.4, 2); near("RF-7 @10", dt_coax_att(16, 10), 2, 4); near("RF-7 @2000", dt_coax_att(16, 2000), 35, 2); near("RF-7 @500", dt_coax_att(16, 500), 14.1, 10);
  dt_vf_save(71); expect("wlasny VF po RF-7", dt_vf_on() && dt_vf_hh() == 71); dt_coax_set(16); expect("i z powrotem RF-7", DT_COAX_IDX == 16); dt_coax_set(0); expect("RG-58 po RF-7", DT_COAX_IDX == 0);
  dt_coax_set(1); keyl("POMIAR"); pl_check("kabel_wynik"); near("dlugosc 10 m RG-8X", M.cab_len, 10, 1); keyl("PASMA"); pl_check("kabel_tabela"); keyl("WRÓĆ");
  { double e = cab_end, k = cab_k; cab_end = -1; keyl("POMIAR"); pl_check("kabel_zwarcie"); cab_k = k * 6; keyl("POMIAR"); pl_check("kabel_balun"); cab_end = e; cab_k = k; keyl("POMIAR"); }
  keyl("KABEL"); keyl("WŁASNY"); pl_check("kabel_vf"); keyl("ANULUJ"); keyl("ANULUJ");
  // dane producentow i tablice, dB na 100 m: LMR-200 150 MHz 13.1, LMR-240 450 MHz 17.3, Cellflex 900 MHz 3.71, H-155 432 MHz 19.8, Ecoflex 10 432 MHz 8.9
  near("LMR-200 @150", dt_coax_att(13, 150), 13.1, 2); near("LMR-240 @450", dt_coax_att(3, 450), 17.3, 2); near("Cellflex @900", dt_coax_att(15, 900), 3.71, 2);
  near("H-155 @432", dt_coax_att(9, 432), 19.8, 2); near("Ecoflex @432", dt_coax_att(12, 432), 8.9, 3); near("Aircell7 @144", dt_coax_att(11, 144), 7.9, 2); near("LMR-400 @150", dt_coax_att(4, 150), 1.5 * 3.2808, 4);
  dt_go(V_ADV, A_COAXT); push(); pl_check("test_kabla_1"); jog(1); pl_check("test_kabla_1b"); keyl("DALEJ"); pl_check("test_kabla_2"); keyl("POMIAR"); pl_check("test_kabla_3"); cab_end = -1; keyl("POMIAR"); pl_check("test_kabla_4"); cab_end = 1;
  U.cx_len10 = 0; U.cx_z0 = 0; pl_check("test_kabla_5");

  printf("Cewki i kondensatory\n");
  attached = PART_RLC; pl_Cp = 40e-12; dt_go(V_ADV, A_LC); push(); live(); pl_check("lc_cewka");
  near("cewka 5 uH", dt_lc_val(LT_L, dt_pt(U.mk)), 5, 3); near("Rs 1.5", dt_lc_val(LT_R, dt_pt(U.mk)), 1.5, 5);
  { freq_t f = 0; int t = dt_lc_res(&f); expect("rezonans wlasny: rownolegly", t == 2); near("...przy", f, 1 / (2 * M_PI * sqrt(pl_L * pl_Cp)), 0.5); }
  keyl("WYKRES"); for (int i = 0; i < LT_COUNT; i++) { live(); snprintf(n, sizeof n, "lc_wykres_%d", i); pl_check(n); keyl("WYKRES"); }
  tap(100, 250); live(); expect("dotyk wykresu przesuwa znacznik", U.mk > 25 && U.mk < 35); keyl("WRÓĆ"); live(); expect("znacznik zostaje", U.view == V_LC && U.mk > 25 && U.mk < 35);
  keyl("AUTO"); live();
  pl_C = 220e-12; pl_R = 0.4; live(); pl_check("lc_kond"); near("220 pF", dt_lc_val(LT_C, dt_pt(U.mk)), 220, 3);
  expect("kondensator bez rezonansu w KF", dt_lc_res(&(freq_t){0}) == 0);
  pl_C = 0; pl_L = 5e-6; pl_Cp = 100e-12; live(); pl_check("lc_trap"); { freq_t f = 0; dt_lc_res(&f); near("trap 5 uH 100 pF", f, 7.1176e6, 0.5); }
  attached = PART_NOTHING; live(); pl_check("lc_nic"); attached = PART_SHORT; live(); pl_check("lc_zwarcie"); attached = PART_RLC;
  keyl("ZAKRES"); live(); expect("ZAKRES: VHF/UHF", U.lc_rng == 1 && frequency0 == 45000000); pl_check("lc_vhf");
  keyl("ZAKRES"); live(); expect("ZAKRES bez wlasnego: wraca KF", U.lc_rng == 0 && frequency0 == 1500000);
  dt_custom_lo = 50000; dt_custom_hi = 1000000; attached = PART_RLC;
  U.lc_rng = 1; keyl("ZAKRES"); expect("wlasny zakres bez kalibracji pomijany", U.lc_rng == 0);
  dt_band = DT_BAND_CUSTOM; dt_go(V_CAL_SETUP, DT_CAL_SEL_BAND); dt_select(); for (int k = 0; k < 2 && U.view == V_CAL_SETUP; k++) dt_select();
  attached = PART_OPEN; push(); attached = PART_SHORT; push(); attached = PART_LOAD; push(); attached = PART_RLC;
  pl_L = 1e-3; pl_R = 8; pl_Cp = 10e-12; U.lc_rng = 2; dt_go(V_ADV, A_LC); push(); live(); pl_check("lc_1mH"); near("1 mH", dt_lc_val(LT_L, dt_pt(U.mk)), 1000, 3);
  keyl("WRÓĆ"); expect("wyjscie przywraca pasmo", U.view == V_ADV && frequency0 == 50000);
  dt_custom_hi = 0; dt_band = -1; dt_open_band(5); live();
  dt_go(V_ADV, A_LC); push(); live(); keyl("WRÓĆ"); dt_go(V_MENU, 0); dt_open_check(); live(); expect("Test anteny znow na 20m", frequency0 < 14000000 && frequency1 > 14350000 && frequency1 < 15000000);

  printf("Kwarce\n");
  attached = PART_XTAL; dt_go(V_ADV, A_XTAL); push(); pl_check("kwarc_start"); keyl("WPISZ"); pl_check("kwarc_wpis"); dt_kp_press('8'); keyl("OK"); expect_view(V_XTAL, 0);
  keyl("POMIAR"); pl_check("kwarc_wynik");
  { double cm = 1 / (4 * M_PI * M_PI * xt_fs * xt_fs * xt_l);
    expect("znaleziony", dt_xt.st == 1); near("fs", U.xt_fs, xt_fs, 0.0003); near("Rs", dt_xt.rs, xt_r, 5); near("Lm", dt_xt.lm, xt_l, 4); near("Cm fF", dt_xt.cm, cm * 1e15, 4);
    near("fp", dt_xt.fp, xt_fs * sqrt(1 + cm / xt_c0), 0.01); near("C0 pF", dt_xt.c0, xt_c0 * 1e12, 8); near("Q", dt_xt.q, 2 * M_PI * xt_fs * xt_l / xt_r, 8); }
  { static const double d[] = {0, 410, 35, -220, 75, 900, 12, -190, 48}; double f0 = xt_fs;     // najblizsze to nr 1, 3, 7, 9
    keyl("DODAJ"); pl_check("kwarc_dodany"); expect("nr 1, DODAJ znika", U.xt_no == 1 && strcmp(M.keys[3], "DODAJ"));
    for (int i = 1; i < 9; i++) { xt_fs = f0 + d[i]; keyl("POMIAR"); dt_build_model(); keyl("DODAJ"); }
    keyl("LISTA"); pl_check("kwarce_lista");
    int h; uint32_t sp, m = dt_xl_pick(4, &h, &sp); printf("  wybor %x rozrzut %u z %d\n", m, sp, h);
    expect("wybrane 1 3 7 9", m == 0x145 && h == 9); expect("rozrzut 48 Hz (+-4)", sp >= 44 && sp <= 52);
    keyl("FILTR"); pl_check("kwarce_filtr");
    float c, r, loss; freq_t fc; expect("filtr policzony", dt_ladder(4, 2400, m, &c, &r, &fc, &loss));
    near("C (model obwodu: 167.6 pF)", c, 167.6, 5); near("R (model: 119)", r, 119, 5); near("straty (model: 2.3 dB)", loss, 2.3, 6);
    tap(160, DT_STATUS_H + 10); pl_check("kwarce_filtr_wpis"); dt_kp_press('8'); keyl("OK"); expect_view(V_XTF, 0); expect("8 kwarcow", dt_xf.n == 8); pl_check("kwarce_filtr8");
    keyl("DÓŁ"); keyl("WPISZ"); dt_kp_press('9'); dt_kp_press('0'); dt_kp_press('0'); dt_kp_press('0'); dt_kp_press('0'); keyl("OK"); expect("szerokosc obcieta do 20000", dt_xf.bw == 20000); pl_check("kwarce_filtr_szeroko");
    dt_xf.bw = 2400; dt_xf.n = 4; keyl("WRÓĆ"); expect_view(V_XTL, 0);
    tap(160, DT_STATUS_H + 30 * 4 + 5); expect("dotyk wybiera wiersz 5", U.view == V_XTL && U.sel == 4); keyl("USUŃ"); expect("usuniety nr 5, reszta zostaje", !dt_xl[4].fs && dt_xl[5].fs);
    keyl("STRONA"); pl_check("kwarce_strona2"); keyl("STRONA"); for (int i = 0; i < 9; i++) dt_xl[i].fs = 0; pl_check("kwarce_pusto"); keyl("FILTR"); pl_check("kwarce_filtr_pusto"); keyl("WRÓĆ"); keyl("WRÓĆ"); expect_view(V_XTAL, 0); xt_fs = f0; }
  attached = PART_NOTHING; keyl("POMIAR"); expect("bez kwarcu: nie znaleziono", dt_xt.st == 3); pl_check("kwarc_brak");

  printf("Baluny\n");
  dt_go(V_ADV, A_BAL); push();
  for (int i = 0; i < DT_BAL_N; i++) { U.sel = i; snprintf(n, sizeof n, "balun_typ_%d", i); pl_check(n); }
  U.sel = 6; push(); attached = PART_XFMR; live(); pl_check("balun_49_swr"); expect("rezystor 2450", dt_bal_r() == 2450);
  { double w = 0; for (double f = 7.0e6; f <= 7.2e6; f += 1e4) { double g = cabs(pl_gamma(PART_XFMR, f)), s = (1 + g) / (1 - g); if (s > w) w = s; } near("SWR na 40m", atof(M.items[3].value), w, 2); }
  keyl("WYKRES"); live(); pl_check("balun_49_wykres"); keyl("WRÓĆ"); expect_view(V_BAL, -1);
  keyl("STRATY"); live(); pl_check("balun_49_bez_thru"); expect("bez THRU prosi o THRU", U.s21_need == 1);
  thru_auto_skip = 0; keyl("THRU"); expect("krok THRU dla KF", U.view == V_CAL_STEP && U.cal_step == 3); attached = PART_THRU; push(); expect_view(V_BAL, -1); expect("gotowe", !U.s21_need && U.bal_loss);
  attached = PART_XFMR; live(); pl_check("balun_49_straty"); expect("rezystor 2400", dt_bal_r() == 2400);
  { double gl = tr_n / tr_rl; near("straty 49:1, dB", dt_bal_db(dt_bal_k(7100000)), 10 * log10((gl + 1 / tr_rc) / gl), 3); }
  keyl("WYKRES"); live(); pl_check("balun_49_straty_wykres"); keyl("WRÓĆ");
  keyl("REZYST."); pl_check("balun_rezystor"); dt_kp_press('2'); dt_kp_press('2'); dt_kp_press('0'); dt_kp_press('0'); keyl("OK"); tr_rl = 2250; live();
  { double gl = tr_n / tr_rl; near("straty z rezystorem 2200, dB", dt_bal_db(dt_bal_k(7100000)), 10 * log10((gl + 1 / tr_rc) / gl), 3); }
  keyl("SWR"); expect("powrot do SWR: rezystor zalecany", dt_bal_r() == 2450);
  keyl("WRÓĆ"); expect_view(V_BALT, 6); keyl("WRÓĆ"); expect_view(V_ADV, A_BAL); attached = PART_ANTENNA; loop_once();

  printf("Filtry i dlawiki\n");
  dt_open_band(3); live();
  static const int fp[] = {PART_BPF, PART_LPF, PART_HPF, PART_NOTCH, PART_FLAT, PART_NOISE};
  dt_go(V_ADV, A_FILTER); push(); pl_check("filtr_start");
  notch_fc = 7.1e6; bpf_fc = 7.1e6; lpf_fc = 9e6; hpf_fc = 5e6;
  for (int i = 0; i < 6; i++) { attached = fp[i]; keyl("POMIAR"); snprintf(n, sizeof n, "filtr_%d", i); pl_check(n); }
  { int b = dt_band; dt_select_band(7); dt_go(V_ADV, A_FILTER); push(); attached = PART_LPF; keyl("POMIAR"); pl_check("filtr_inne_pasmo"); dt_select_band(b); dt_go(V_ADV, A_FILTER); push(); }
  attached = PART_BPF; keyl("WYKRES"); live(); pl_check("tlumienie"); long_push();
  dt_go(V_ADV, A_CHOKE); push(); pl_check("dlawik_start"); attached = PART_CHOKE; keyl("POMIAR"); pl_check("dlawik"); keyl("SŁUPKI"); pl_check("dlawik_slupki"); keyl("LISTA"); dt_build_model(); expect("lista", M.n_items == 12 && !U.ck_bars);
  U.sel = 11; pl_check("dlawik_2m"); keyl("POMIAR"); pl_check("dlawik_krok1"); U.ck_err = 1; pl_check("dlawik_krok1_blad"); U.ck_step = 2; U.ck_err = 0; pl_check("dlawik_krok2"); U.ck_step = 0;

  printf("Kalkulatory\n"); attached = PART_ANTENNA;
  dt_open_band(3); dt_go(V_MENU, M_CALC); push(); expect_view(V_CALC, 0); pl_check("kalkulatory");
  for (int c = 0; c < C_COUNT; c++) { dt_go(V_CALC, c); push(); expect_view(V_CALCF, 0); snprintf(n, sizeof n, "kalk_%02d", c); pl_check(n); }
  { float o[3];
    #define CALC(c, a, b, d) dt_calc_run(c, (float[3]){a, b, d}, o)
    CALC(C_DIPOL, 7.1f, 0.95f, 0); near("dipol 7.1 MHz, m", o[1], 299.792458 / 7.1 / 2 * 0.95, 0.1); near("ramie", o[0], o[1] / 2, 0.1);
    CALC(C_GP, 14.1f, 0.95f, 0); near("GP 14.1", o[0], 299.792458 / 14.1 / 4 * 0.95, 0.1);
    CALC(C_STUB, 7.1f, 0.66f, 0); near("cwierc fali RG-58", o[0], 299.792458 / 7.1 / 4 * 0.66, 0.1);
    CALC(C_LOSS, 0, 14.2f, 20); near("moc na koncu", o[2], 100 * pow(10, -o[1] / 10), 1.5);
    CALC(C_VF, 10, 4.947f, 0); near("VF 10 m, 4.947 MHz", o[0], 0.66, 0.2);
    CALC(C_LC, 5, 100, 0); near("5 uH 100 pF, MHz", o[0], 1 / (2 * M_PI * sqrt(5e-6 * 100e-12)) / 1e6, 0.1); near("X", o[1], sqrt(5e-6 / 100e-12), 0.1);
    CALC(C_TRAP, 7.1f, 5, 0); near("trap C, pF", o[0], 1e12 / (pow(2 * M_PI * 7.1e6, 2) * 5e-6), 0.1);
    CALC(C_BALUN, 50, 2450, 2); near("49:1", o[0], 49, 0.1); near("zwoje wtorne", o[2], 14, 0.1);
    CALC(C_COIL, 25.4f, 25.4f, 10); near("Wheeler 1x1 cal 10 zw.", o[0], 100.0 / 58, 0.2);
    CALC(C_TOROID, 5.7f, 20, 7.1f); near("toroid", o[0], 2.28, 0.1); }
  // Dopasowanie LC: kazdy uklad sprawdzony wprost, impedancja widziana od radia musi wyjsc 50 omow
  { static const float z[][2] = {{100, 0}, {20, 0}, {25, -80}, {25, 80}, {200, 150}, {49, 60}, {50, 40}, {2450, 0}, {5, -300}}; int bad = 0, tot = 0;
    for (int i = 0; i < 9; i++) { float xs, b; bool ant; int c = dt_match(z[i][0], z[i][1], 0, &xs, &b, &ant); if (c < 2) bad++;
      for (int k = 0; k < c; k++, tot++) { dt_match(z[i][0], z[i][1], k, &xs, &b, &ant); double complex Z = z[i][0] + I * z[i][1];
        Z = ant ? I * xs + 1 / (1 / Z + I * b) : 1 / (1 / (Z + I * xs) + I * b); if (cabs(Z - 50) > 0.1) { bad++; printf("  FAIL uklad %d %d: %f %f\n", i, k, creal(Z), cimag(Z)); } } }
    printf("  sprawdzono ukladow: %d\n", tot); expect("dopasowanie LC daje 50 omow", !bad); }
  res[0].fr = 14.05e6; dt_open_band(5); live(); dt_go(V_CALC, C_MATCH); pl_check("kalk_lista_match"); push(); pl_check("kalk_match_antena");
  { float gr, gi, r, x; dt_point(dt_bal_k(dt_target_freq ? dt_target_freq : dt_band_center(5)), &gr, &gi, &r, &x); near("R z Testu anteny", dt_calc_v[C_MATCH][1], r, 0.1); }
  keyl("INNY"); pl_check("kalk_match_inny"); keyl("DÓŁ"); keyl("DÓŁ"); keyl("WPISZ"); pl_check("kalk_match_minus"); dt_kp_press('8'); dt_kp_press('0'); keyl("MINUS"); expect("X = -80", dt_calc_v[C_MATCH][2] == -80 && U.view == V_CALCF); pl_check("kalk_match_x80");
  dt_calc_v[C_MATCH][1] = 50; dt_calc_v[C_MATCH][2] = 0; pl_check("kalk_match_50");
  { float o[3], v[3] = {3.6f, 110, 0.95f}; dt_calc_run(C_EFCOIL, v, o); near("endfed 80m do cewki (ARRL 20.4)", o[0], 20.4, 4); near("koncowka 80m (ARRL 2.5)", o[1], 2.5, 8);
    v[0] = 7.1f; v[1] = 34; dt_calc_run(C_EFCOIL, v, o); near("endfed 40m do cewki", o[0], 10.1, 2); near("koncowka 40m", o[1], 1.9, 8);
    v[1] = 0.001f; dt_calc_run(C_EFCOIL, v, o); near("bez cewki: pol fali", o[2], 149.896 / 7.1 * 0.95, 0.5); }
  dt_go(V_CALC, C_MATCH); pl_check("shot_lista"); tap(10, 10); expect("zrzut 1", !strcmp(sim_shot, "out/EKRAN001.BMP") && U.view == V_CALC); expect("po zrzucie ekran narysowany od nowa", !U.dirty);
  dt_open_band(5); dt_go(V_CHART, 0); live(); live(); pl_check("shot_wykres"); tap(10, 10); expect("zrzut 2", !strcmp(sim_shot, "out/EKRAN002.BMP") && U.view == V_CHART);
  dt_go(V_CALC, 0); dt_render(); dt_shot(); shot("shot_pasek"); dt_render(); sim_card = 0; dt_shot(); shot("shot_brak"); sim_card = 1; sim_card_left = 1000; dt_render(); dt_shot(); shot("shot_pelna"); sim_card_left = 1 << 30; dt_render();
  tap(60, 10); expect_view(V_HELP, 0); push();
  dt_go(V_CALC, C_DIPOL); push(); keyl("WPISZ"); pl_check("kalk_wpis"); dt_kp_press('3'); dt_kp_press('.'); dt_kp_press('6'); keyl("OK"); dt_build_model(); expect("wpisane 3.6", !strcmp(M.items[0].value, "3.6") && U.view == V_CALCF);
  keyl("DÓŁ"); keyl("WPISZ"); dt_kp_press('0'); keyl("OK"); expect("zero odrzucone", U.view == V_KEYPAD && U.kp_err); pl_check("kalk_zero"); long_push(); expect_view(V_CALCF, 1);
  tap(160, DT_STATUS_H + 10); expect("dotyk wiersza otwiera klawiature", U.view == V_KEYPAD); push(); expect_view(V_CALCF, 0); long_push(); expect_view(V_CALC, 0); long_push(); expect_view(V_MENU, M_CALC);

  printf("Pomoc\n");
  static const uint8_t hv[] = {V_MENU, V_CHECK, V_MULTI, V_CHART, V_CABLE, V_COAXT, V_TUNE, V_SAVED, V_CUSTOM, V_SETTINGS, V_ADV, V_FILTER, V_CHOKE, V_LC, V_XTAL, V_BAL, V_CALC};
  for (unsigned i = 0; i < sizeof hv; i++) { U.chart = 0; U.help_from = hv[i]; U.view = V_HELP; snprintf(n, sizeof n, "pomoc_%s", view_name[hv[i]]); pl_check(n); expect("cala pomoc widoczna", !dt_help_clipped); }
  U.chart = DT_CHART_LOSS; U.help_from = V_CHART; pl_check("pomoc_tlumienie"); expect("cala pomoc widoczna", !dt_help_clipped);
  for (int t = 0; t < DT_THEME_COUNT; t++) { DT_CFG_THEME = (DT_CFG_THEME & 0xF0) | t; U.view = V_BALT; U.sel = 6; snprintf(n, sizeof n, "motyw_%d", t); pl_check(n); }
  printf("\n%s: %d\n", fails ? "BLEDY" : "WSZYSTKO OK", fails);
  return fails != 0;
}
#endif
