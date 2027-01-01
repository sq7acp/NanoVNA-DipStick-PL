  // DipStick PL: kalkulatory, L / C w strojeniu, straty kabla, logo
  printf("PL. Kalkulatory, L / C, logo\n");
  { char m[128];
    raw_scale = 1.0; load_scale = 1.0; real_h = 0; weak_uhf = 0; glitch = 0; cab_z0 = 50;
    l_cal_begin(0); loop_once(); attached = PART_OPEN; keyl("MIERZ"); attached = PART_SHORT; keyl("MIERZ"); attached = PART_LOAD; keyl("MIERZ");
    expect("kalibracja CALE KF", L.view == LV_CAL_DONE && !L.cal_bad);
#define TYPE(t) do { for (const char *p = (t); *p; p++) { int k; for (k = 0; k < 12 && l_kp_keys[k] != *p; k++) ; tap((k % 3) * 80 + 40, L_KP_Y + (k / 3) * L_KP_ROW_H + 20); } } while (0)
    long_push(); l_go(LV_MENU, LM_CALC); push(); expect("menu -> kalkulatory", L.view == LV_CALC && l_list_len() == C_COUNT); screen("pl_kalkulatory");
    keyl("DÓŁ"); screen("pl_kalkulatory2");
    attached = PART_ANTENNA; n_res = 1; res[0].fr = 7.1e6; res[0].rr = 100; res[0].q = 12;
    for (int c = 0; c < C_COUNT; c++) {
      l_go(LV_CALC, c); push(); expect("otwiera sie formularz", L.view == LV_CALCF && L.calc == c);
      snprintf(m, sizeof m, "pl_kalk_%02d", c); screen(m);
      long_push(); expect("i wraca na swoj wiersz listy", L.view == LV_CALC && L.sel == c);
    }
    l_calc_open(C_DIPOL); tap(120, L_CF_Y + 10); expect("dotkniecie wiersza: klawiatura", L.view == LV_KEYPAD && L.sel == 0);
    TYPE("7.1"); screen("pl_klawiatura"); keyl("OK"); expect("7.1 wpisane", L.view == LV_CALCF && fabsf(L.cv[0] - 7.1f) < 1e-4f);
    float o[3]; l_calc_run(C_DIPOL, L.cv, o); expect("dipol 7.1 MHz, K 0.95: 20.06 m, ramie 10.03", fabsf(o[1] - 20.057f) < 0.01f && fabsf(o[0] - 10.028f) < 0.01f);
    keyl("DÓŁ"); expect("DOL: nastepna dana", L.sel == 1); keyl("WPISZ"); keyl("OK"); expect("puste OK: bez zmian", fabsf(L.cv[1] - 0.95f) < 1e-5f && L.sel == 1);
    keyl("WPISZ"); keyl("WRÓĆ"); expect("WROC z klawiatury do formularza", L.view == LV_CALCF && L.sel == 1);
    { float v[3] = {5, 100, 0}; l_calc_run(C_LC, v, o); expect("LC 5 uH 100 pF: 7.118 MHz, 223.6 om", fabsf(o[0] - 1 / (2 * M_PI * sqrt(5e-6 * 100e-12)) / 1e6) < 0.003 && fabsf(o[1] - 223.6f) < 0.2f); }
    { float v[3] = {7.1f, 5, 0}; l_calc_run(C_TRAP, v, o); expect("trap 7.1 MHz 5 uH: 100.5 pF", fabsf(o[0] - 1e12 / (pow(2 * M_PI * 7.1e6, 2) * 5e-6)) < 0.1); }
    { float v[3] = {50, 2450, 2}; l_calc_run(C_BALUN, v, o); expect("balun 49:1, 2 na 14", fabsf(o[0] - 49) < 1e-3f && fabsf(o[2] - 14) < 1e-3f); }
    { float v[3] = {3.6f, 110, 0.95f}; l_calc_run(C_EFCOIL, v, o); expect("endfed z cewka 80m: ok. 19.8 + 2.4 m", o[0] > 19.5f && o[0] < 20.1f && o[1] > 1.5f && o[1] < 3.5f && fabsf(o[2] - o[0] - o[1]) < 1e-3f); }
    { float v[3] = {16, 14.2f, 20}; l_calc_run(C_LOSS, v, o); expect("RF-7 na 14.2 MHz", !strcmp(l_coax[16].name, "RF-7") && fabsf(o[0] - (0.599f * sqrtf(14.2f) + 0.0041f * 14.2f)) < 0.01f && fabsf(o[2] - 100 * powf(10, -o[1] / 10)) < 0.1f); }
    // Dopasowanie: kazdy uklad przeliczony od nowa liczbami zespolonymi musi dac 50 omow
    { int bad = 0, sets = 0; static const float RR[] = {5, 12, 25, 49, 60, 100, 300, 1500}, XX[] = {-400, -80, -10, 0, 25, 150, 900};
      for (int i = 0; i < 8; i++) for (int j = 0; j < 7; j++) { float xs, bp; bool an; int n = l_match(RR[i], XX[j], 0, &xs, &bp, &an); if (n < 2) bad++;
        for (int k = 0; k < n; k++) { l_match(RR[i], XX[j], k, &xs, &bp, &an); double complex z = RR[i] + I * XX[j];
          if (an) z = 1 / (1 / z + I * bp) + I * xs; else z = 1 / (1 / (z + I * xs) + I * bp);
          sets++; if (cabs(z - 50) > 0.5) bad++; } }
      snprintf(m, sizeof m, "dopasowanie LC: %d ukladow daje 50 omow", sets); expect(m, !bad); }
    l_open_band(3); l_go(LV_CHECK, 0); loop_once(); loop_once(); float er, ex, es; dt_at_freq(dt_target_freq, &es, &er, &ex);
    keyl("MENU"); L.sel = LM_CALC; push(); L.sel = C_MATCH; push();
    expect("dopasowanie bierze R i X z Testu anteny", L.view == LV_CALCF && L.calc == C_MATCH && fabsf(L.cv[1] - er) < 0.5f && fabsf(L.cv[2] - ex) < 0.5f && fabsf(L.cv[0] - dt_target_freq / 1e6f) < 0.002f); screen("pl_match_antena");
    keyl("INNY"); screen("pl_match_inny");
    L.sel = 2; push(); TYPE("35"); keyl("+/-"); screen("pl_minus"); keyl("OK"); expect("X ujemne: -35", fabsf(L.cv[2] + 35) < 1e-4f); screen("pl_match_minus");
    L.cv[1] = 50; L.cv[2] = 0; screen("pl_match_zbedne"); L.cv[1] = 0; screen("pl_match_zero");
    for (int i = 0; i < L_COAX_COUNT; i++) { L.calc = C_LOSS; L.cv[0] = i; L.cv[1] = 14.2f; L.cv[2] = 20; L.sel = 0; if (i == 0 || i == 10 || i == 15 || i == 16) { snprintf(m, sizeof m, "pl_kabel_%d", i); screen(m); } else { L.dirty = true; l_render(); } }
    push(); expect("ZMIEN: po ostatnim pierwszy kabel", (int)L.cv[0] == 0);
    // Pasmo z listy zostaje na ekranie, z ktorego otwarto liste (zgloszenie testera, 1.0)
    { static const uint8_t VV[3] = {LV_CHECK, LV_CHART, LV_SMITH}; static const uint8_t MM[3] = {LM_CHECK, LM_CHART, LM_SMITH};
      for (int i = 0; i < 3; i++) {
        l_open_band(3); l_go(LV_MENU, MM[i]); push(); loop_once(); keyl("PASMA"); expect("lista stoi na biezacym pasmie", L.view == LV_BANDS && L.sel == 3);
        L.sel = 5; push(); loop_once(); expect("wybor pokretlem: ten sam ekran, nowe pasmo", L.view == VV[i] && dt_band == 5 && L.have);
        keyl("PASMA"); tap(100, L_BAR_H + 3 * L_ROW_H + 10); loop_once(); expect("wybor palcem: ten sam ekran, nowe pasmo", L.view == VV[i] && dt_band == 3 && L.have);
        keyl("PASMA"); L.sel = 4; keyl("OTWÓRZ"); expect("przycisk OTWORZ tak samo", L.view == VV[i] && dt_band == 4);
        keyl("PASMO+"); expect("PASMO+ dalej dziala", L.view == VV[i] && dt_band == 5);
        keyl("PASMA"); L.sel = DT_BAND_CUSTOM; push(); expect("wlasny zakres tak samo", L.view == VV[i] && dt_band == DT_BAND_CUSTOM);
        keyl("PASMA"); keyl("ZMIEŃ"); TYPE("50"); keyl("MHz"); TYPE("54"); keyl("MHz"); expect("wpisany zakres tak samo", L.view == VV[i] && dt_band == DT_BAND_CUSTOM);
        keyl("PASMA"); keyl("MENU"); expect("MENU z listy", L.view == LV_MENU && L.sel == MM[i]);
        dt_band = -1; push(); expect("bez pasma: najpierw lista", L.view == LV_BANDS); L.sel = 3; push(); expect("...a potem wybrany ekran", L.view == VV[i] && dt_band == 3);
      } }
    // L i C w strojeniu
    char b[24]; l_lc_text(b, sizeof b, 2 * M_PI * 7.1e6 * 2.35e-6, 7100000); expect("2.35 uH", !strcmp(b, "2.35 uH"));
    l_lc_text(b, sizeof b, -1 / (2 * M_PI * 7.1e6 * 120e-12), 7100000); expect("120.0 pF", !strcmp(b, "120.0 pF"));
    l_lc_text(b, sizeof b, 0, 7100000); expect("zero: kreska", !strcmp(b, "-"));
    l_open_band(3); l_go(LV_MENU, LM_TUNE); push(); L.tune_f = 7300000; l_tune_apply(); loop_once(); loop_once(); screen("pl_strojenie_L");
    L.tune_f = 6900000; l_tune_apply(); loop_once(); loop_once(); screen("pl_strojenie_C"); live_check("strojenie C"); long_push();
    // kabel: straty zmierzone zgadzaja sie z symulowanym
    attached = PART_CABLE; cab_len = 20; cab_vf = 0.84; cab_end = 1; cab_k = 0.06; cab_disp = 0; L_CFG_COAX = 16; l_go(LV_MENU, LM_CABLE); push(); keyl("MIERZ");
    expect("20 m RF-7", (L.cab.flags & DT_CABLE_VALID) && fabsf(299792458.0f * 0.84f * L.cab.delay / 2 - 20) < 0.4f);
    snprintf(m, sizeof m, "straty %.2f dB przy %.0f MHz, w symulatorze %.2f", L.cab.loss_hi, L.cab.f_hi / 1e6, cab_k * sqrt(L.cab.f_hi / 1e6) * 2); expect(m, fabs(L.cab.loss_hi - cab_k * sqrt(L.cab.f_hi / 1e6) * 2) < 0.15); screen("pl_kabel");
    long_push(); attached = PART_ANTENNA;
    // kreski nad literami: SKROC -> W PUNKT nie zostawia sladow
    l_open_band(3); l_go(LV_CHECK, 0); res[0].fr = 7.05e6; loop_once(); loop_once(); screen("pl_test_skroc"); res[0].fr = 7.15e6; loop_once(); live_check("test anteny, zmiana porady"); screen("pl_test_wydluz");
    for (int i = 0; i < DT_BANDS_ALL; i++) { l_go(LV_BANDS, i); L.dirty = true; l_render(); }
    l_go(LV_BANDS, 24); screen("pl_pasma"); l_go(LV_SETTINGS, 0); screen("pl_ustawienia"); l_go(LV_ABOUT, 0); screen("pl_o_programie");
    lite_overflow = 0; l_splash(); shot("pl_logo"); expect("logo miesci sie na ekranie", lite_overflow == 0); }
#ifndef DT_SIM_US
  { memset(config._reserved, 0, sizeof config._reserved); expect("nieustawiony region: Region 1", l_itu_load() == DT_ITU_R1);
    for (int r = 1; r <= 3; r++) { l_itu_store(r); expect("region zapamietany", l_itu_load() == r); }
    config._reserved[1] = 0; dt_ui_start(); expect("start: metry", L_CFG_FLAGS & L_FLAG_METRES); }
#endif
