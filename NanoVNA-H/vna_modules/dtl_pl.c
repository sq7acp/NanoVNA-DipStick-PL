// DipStick PL: kalkulatory i logo startowe dla NanoVNA-H 2,8 cala, SQ7ACP. Dolaczane przez dtl_ui.c.
static void l_calc_run(int c, const float *v, float *o) {
  const float a = v[0], b = v[1], d = v[2];
  o[0] = o[1] = o[2] = -1;                         // ujemne: nie da sie policzyc
  switch (c) {
  case C_DIPOL:  if (a > 0) { o[1] = 149.896f / a * b; o[0] = o[1] / 2; } break;
  case C_GP:     if (a > 0) { o[0] = 74.948f / a * b; o[1] = o[0] * 1.025f; } break;
  case C_EFHW:   if (a > 0) { o[0] = 149.896f / a * b; o[1] = 299.792f / a * 0.05f; } break;
  case C_EFCOIL: if (a > 0) { o[0] = 74.948f / a * d; o[1] = o[0] * 0.63661977f * vna_atan2f(480, 6.2831853f * a * b); o[2] = o[0] + o[1]; } break;
  case C_LOOP:   if (a > 0) { o[0] = 306.3f / a; o[1] = o[0] / 4; o[2] = o[0] / 3; } break;
  case C_STUB:   if (a > 0) { o[0] = 74.948f / a * b; o[1] = 2 * o[0]; } break;
  case C_LOSS:   o[0] = l_coax_att((int)a, b); o[1] = o[0] * d / 100; o[2] = 100 * vna_expf(-0.2302585f * o[1]); break;
  case C_LC:     if (a > 0 && b > 0) { o[0] = 159.15494f / vna_sqrtf(a * b); o[1] = 1000 * vna_sqrtf(a / b); } break;
  case C_TRAP:   if (a > 0 && b > 0) { o[0] = 25330.296f / (a * a * b); o[1] = 6.2831853f * a * b; } break;
  case C_BALUN:  if (a > 0 && b > 0) { o[0] = b / a; o[1] = vna_sqrtf(o[0]); o[2] = o[1] * d; } break;
  case C_COIL:   if (a > 0) o[0] = d * d * a * a / (457.2f * a + 1016 * b); break;
  case C_TOROID: o[0] = a * b * b / 1000; o[1] = 6.2831853f * d * o[0]; break;
  }
}

// Dopasowanie R + jX do 50 omow jednym L i jednym C, jak w wersji dla H4: zwraca liczbe ukladow,
// w xs (omy), bp (simensy) i ant wpisuje ten o numerze n. Najpierw dolnoprzepustowe.
static int l_match(float r, float x, int n, float *xs, float *bp, bool *ant) {
  int c = 0;
  float g = r / (r * r + x * x);
  for (int i = 0; i < 8; i++) {
    float s = i & 1 ? -1 : 1, a, p;
    bool at_ant = !(i & 2);
    if (at_ant) {
      if (!(g < 0.01999f)) continue;
      float bt = s * vna_sqrtf(g * (0.02f - g));
      a = 50 * bt / g; p = bt + x / (r * r + x * x);
    } else {
      if (!(r < 49.99f)) continue;
      float xt = s * vna_sqrtf(r * (50 - r));
      a = xt - x; p = xt / (50 * r);
    }
    if ((a > 0 && p > 0) != (i < 4)) continue;
    if (c++ == n) { *xs = a; *bp = p; *ant = at_ant; }
  }
  return c;
}

// Liczba: tyle cyfr, ile ma sens; trim: bez zer na koncu (dane wpisane)
static void l_num(char *b, int n, float v, bool trim) {
  float a = v < 0 ? -v : v;
  const char *f = a < 9.9995f || (trim && a < 999) ? "%.3f" : a < 99.995f ? "%.2f" : a < 999.95f ? "%.1f" : "%.0f";
  plot_printf(b, n, f, ARG_F(v));
  if (trim && strchr(b, '.')) {
    int k = strlen(b);
    while (b[k - 1] == '0') b[--k] = 0;
    if (b[k - 1] == '.') b[k - 1] = 0;
  }
}

// Tekst lamany na slowach do szerokosci w; zwraca y pod ostatnim wierszem
static int l_para(int x, int y, int w, pixel_t c, const char *s) {
  char ln[48];
  while (*s) {
    int n = 0, cut = 0, px = 0;
    for (; s[n] && n < (int)sizeof ln - 1; n++) {
      if (s[n] == ' ') cut = n;
      const dt_glyph_t *g = l_glyph(&dt_font_smallb, (uint8_t)s[n]);
      if (g) px += g->adv;
      if (px > w && cut) break;
    }
    if (s[n] && cut) n = cut;
    memcpy(ln, s, n); ln[n] = 0;
    l_text(x, y, 0, 1, c, C_BG, ln);
    y += 14; s += n;
    while (*s == ' ') s++;
  }
  return y;
}

static __attribute__((noinline)) void l_calc_row(int y, bool on, const char *label, const char *val, pixel_t c) {
  pixel_t bg = on ? C_KEY : C_BG;
  l_fill(0, y, L_W, L_CF_H, bg);
  if (on) l_fill(0, y, 4, L_CF_H, C_ACCENT);
  l_text(12, y + 9, 0, 1, C_MUTED, bg, label);
  l_text(L_W - 8, y + 4, 2, 2, c, bg, val);
}

static __attribute__((noinline)) void l_calc_screen(void) {
  const l_calc_t *c = &l_calcs[L.calc];
  char b[20];
  float o[3];
  int y = L_CF_Y, k = l_calc_ins(L.calc);
  const char *note = c->note;
  l_title(c->title, NULL);
  l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
  for (int i = 0; i < k; i++, y += L_CF_H) {
    l_num(b, sizeof b, L.cv[i], true);
    l_calc_row(y, i == L.sel, c->in[i], L.calc == C_LOSS && !i ? l_coax[(int)L.cv[0]].name : b, C_ACCENT);
  }
  l_hline(y + 2, C_LINE);
  y += 5;
  float xs = 0, bp = 0; bool ant = false; int n = 0;
  if (L.calc == C_MATCH) {
    if (L.cv[0] > 0 && L.cv[1] > 0) n = l_match(L.cv[1], L.cv[2], 0, &xs, &bp, &ant);
    if (n) { L.calc_n %= n; l_match(L.cv[1], L.cv[2], L.calc_n, &xs, &bp, &ant); }
    else note = L.cv[0] > 0 && L.cv[1] > 0 ? "Nic nie trzeba: antena ma już 50 " OHM "." : "Częstotliwość i R muszą być większe od zera.";
  } else l_calc_run(L.calc, L.cv, o);
  for (int i = 0; i < 3 && c->out[i]; i++, y += L_CF_H) {
    if (L.calc == C_MATCH) {
      float x = !n || (i && bp < 1e-5f && bp > -1e-5f) ? 0 : i ? -1 / bp : xs;
      if (i == 2) strcpy(b, !n ? "-" : ant ? "antenie" : "radiu");
      else { if (!i && x < 0.5f && x > -0.5f) x = 0; l_lc_text(b, sizeof b, x, (freq_t)(L.cv[0] * 1e6f)); }
    } else if (o[i] < 0) strcpy(b, "-");
    else {
      l_num(b, sizeof b, o[i], false);
      if (L.calc <= C_STUB) strcat(b, " m");
    }
    l_calc_row(y, false, c->out[i], b, C_GOOD);
  }
  l_para(12, y + 6, L_W - 20, C_MUTED, note);
  l_keys("WRÓĆ", "GÓRA", L.calc == C_MATCH ? "INNY" : "DÓŁ", L.calc == C_LOSS && !L.sel ? "ZMIEŃ" : "WPISZ");
}

static void l_calc_open(int c) {
  L.calc = c; L.calc_n = 0;
  freq_t t = dt_band < 0 ? 0 : dt_target_freq ? dt_target_freq : dt_band_center(dt_band);
  for (int i = 0; i < 3; i++) {
    L.cv[i] = l_calcs[c].def[i];
    if (t && l_calcs[c].in[i] == l_calcs[C_DIPOL].in[0]) L.cv[i] = (float)(t / 1000) / 1000.0f;
  }
  if (c == C_LOSS) L.cv[0] = L_CFG_COAX % L_COAX_COUNT;
  if (c == C_STUB) L.cv[1] = l_coax[L_CFG_COAX % L_COAX_COUNT].vf;
  // Antena jest zmierzona i skalibrowana: jej R i X na celu
  if (c == C_MATCH && L.have && l_cal_ok() && t >= frequency0 && t <= frequency1 && (L.res.flags & 0x80) && !(L.res.flags & 0x40)) {
    float s;
    dt_at_freq(t, &s, &L.cv[1], &L.cv[2]);
  }
  l_go(LV_CALCF, 0);
}
static void l_calc_edit(void) {
  if (L.calc == C_LOSS && !L.sel) { L.cv[0] = ((int)L.cv[0] + 1) % L_COAX_COUNT; L.dirty = true; return; }
  l_kp_open(L_KP_CALC + L.sel);
}
static bool l_kp_signed(void) { return L.calc == C_MATCH && L.kp_target == L_KP_CALC + 2; }
static void l_calc_typed(void) {
  int i = L.kp_target - L_KP_CALC;
  float v = 0, d = 0;
  for (const char *s = L.kp; *s; s++) {
    if (*s == '-') continue;
    if (*s == '.') { d = 1; continue; }
    if (d > 0) { d *= 0.1f; v += d * (*s - '0'); } else v = v * 10 + (*s - '0');
  }
  if (L.kp[0]) L.cv[i] = L.kp[0] == '-' ? -v : v;  // nic nie wpisano: bez zmian
  l_go(LV_CALCF, i);
}

static void l_splash(void) {
  l_fill(0, 0, L_W, L_H, C_BG);
  for (int i = 0; i < 5; i++) l_fill(15, 40 + i * 28, 211, 1, C_LINE);
  for (int i = 0; i < 8; i++) l_fill(15 + i * 30, 40, 1, 113, C_LINE);
  for (int i = 0, p = 0; i < 210; i += 2) {         // krzywa SWR z dolkiem posrodku
    int d = i - 104, y = 146 - 98 * d * d / (d * d + 760), a = p && p < y ? p : y, z = p > y ? p : y;
    l_fill(15 + i, a, 3, z - a + 3, C_ACCENT);
    p = y;
  }
  l_fill(116, 143, 8, 8, C_GOOD);
  l_text(L_W / 2, 170, 1, 6, C_TEXT, C_BG, "SQ7ACP");
  l_fill(15, 224, 211, 3, C_ACCENT);
  l_text(L_W / 2, 238, 1, 2, C_ACCENT, C_BG, "NanoVNA DipStick PL");
  l_text(L_W / 2, 264, 1, 1, C_TEXT, C_BG, DT_LITE_PL);
  l_text(L_W / 2, 300, 1, 1, C_MUTED, C_BG, "na bazie DipStick, Dude Tested");
}
