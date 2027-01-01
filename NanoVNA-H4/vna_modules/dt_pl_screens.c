/*
 * DipStick PL (SQ7ACP): rysowanie ekranow dodanych w polskiej edycji (dane daje dt_pl_ui.c).
 * Plik wlaczany przez dt_screens.c. GPL v3 lub nowsza.
 */

// Formularz: duza liczba (opcjonalnie), wiersze do wpisania, wyniki i opis
static void build_form(const dt_model_t *m) {
  int y = DT_STATUS_H;
  if (m->hero) {
    highlight(y, 100, T->accent);
    dt_text(18, y + 8, &dt_font_small, T->muted, DT_LEFT, m->hero_lab);
    if (m->hero_num) {
      dt_text(14, y + 14, &dt_font_huge, T->strong, DT_LEFT, m->hero_num);
      dt_text(14 + dt_text_width(&dt_font_huge, m->hero_num) + 6, y + 62, &dt_font_big, T->text, DT_LEFT, m->hero_unit);
      dt_text(DT_W - 14, y + 8, &dt_font_small, T->good, DT_RIGHT, m->hero_tag);
    }
    y += 100;
  }
  for (int i = 0; i < m->n_items; i++) {
    const dt_item_t *it = &m->items[i];
    if (i < m->form_in) {                              // wiersz do wpisania: tej samej wysokosci co na listach (dotyk)
      bool sel = i == m->sel;
      if (sel) highlight(y, DT_LIST_ROW_H, T->accent); else dt_hline(0, y + DT_LIST_ROW_H - 1, DT_W, 1, T->rule);
      dt_text(18, y + (DT_LIST_ROW_H - dt_font_body.height) / 2, &dt_font_body, T->text, DT_LEFT, it->label);
      int w = dt_text_width(&dt_font_big, it->value) + 16;
      dt_frame(DT_W - 6 - w, y + 4, w, DT_LIST_ROW_H - 9, 1, sel ? T->accent : T->border);
      dt_text(DT_W - 14, y + (DT_LIST_ROW_H - 1 - dt_font_big.height) / 2, &dt_font_big, T->accent_text, DT_RIGHT, it->value);
      y += DT_LIST_ROW_H;
    } else if (m->hero) { row(y, 29, it->label, it->value, i ? T->text : T->accent_text); y += 29; }
    else {
      if (i == m->form_in) { dt_hline(0, y, DT_W, 2, T->border); y += 2; }
      dt_text(18, y + (36 - dt_font_body.height) / 2, &dt_font_body, T->muted, DT_LEFT, it->label);
      dt_text(DT_W - 14, y + (36 - dt_font_big.height) / 2, &dt_font_big, T->good, DT_RIGHT, it->value);
      dt_hline(0, y + 35, DT_W, 1, T->rule);
      y += 36;
    }
  }
  if (m->note) wrap(18, y + 12, DT_W - 36, &dt_font_body, T->para, m->note, 18);
  soft_keys(m);
}

// Wykres jednej wielkosci w funkcji czestotliwosci
static void build_gen_chart(const dt_model_t *m) {
  char b[24];
  int y = DT_STATUS_H, y0 = DT_CHART_PY, h = DT_CHART_PH;
  highlight(y, 90, T->accent);
  dt_text(18, y + 6, &dt_font_small, T->muted, DT_LEFT, "ZNACZNIK");
  dt_text(DT_W - 14, y + 6, &dt_font_small, T->trace_color, DT_RIGHT, m->gen_name);
  if (m->chart_n < 2) dt_text(18, y + 30, &dt_font_body, T->para, DT_LEFT, "Mierzę...");
  else {
    dt_fmt_freq(b, m->mk_f);
    dt_text(18, y + 26, &dt_font_big, T->strong, DT_LEFT, dt_strdup(b));
    dt_text(DT_W - 14, y + 26, &dt_font_big, T->trace_color, DT_RIGHT, m->gen_txt);
  }
  if (m->note) dt_text(18, y + 64, &dt_font_small, T->muted, DT_LEFT, m->note);
  chart_frame(m);
  if (m->chart_n >= 2) {
    float s = (float)(h - 3) / (m->gen_hi - m->gen_lo);
    for (int i = 1; i < 4; i++) dt_hline(DT_CHART_PX, y0 + h * i / 4, DT_CHART_PW, 1, i == 2 && m->gen_bot[0] == MINUS[0] ? T->border : T->rule);
    for (int i = 0; i < m->chart_n; i++) {
      float v = m->ca[i];
      if (!(v < m->gen_hi)) v = m->gen_hi;
      if (v < m->gen_lo) v = m->gen_lo;
      dt_pts[2 * i] = chart_x(m, i); dt_pts[2 * i + 1] = y0 + h - 2 - (int)((v - m->gen_lo) * s);
    }
    dt_text(DT_CHART_PX + 4, y0 + 3, &dt_font_small, T->muted, DT_LEFT, m->gen_top);
    dt_text(DT_CHART_PX + 4, y0 + h - 16, &dt_font_small, T->muted, DT_LEFT, m->gen_bot);
    dt_polyline(dt_pts, m->chart_n, 2, T->trace_color);
    chart_marker(m);
  }
  soft_keys(m);
}

// Dlawik: pasma obok siebie jako slupki, z liniami 20 i 30 dB
static void build_bars(const dt_model_t *m) {
  int y = DT_STATUS_H, x0 = 62, w = DT_W - 14 - x0;     // pelna szerokosc: 50 dB
  dt_text(18, y + 5, &dt_font_small, T->muted, DT_LEFT, "dB");
  for (int d = 10; d <= 50; d += 10) {
    char b[4]; dt_fmt_uint(b, (uint32_t)d);
    dt_text(x0 + w * d / 50, y + 5, &dt_font_small, T->muted, d == 50 ? DT_RIGHT : DT_CENTER, dt_strdup(b));
  }
  y += 24;
  for (int i = 0; i < m->n_items; i++) {
    int r = y + i * 29, v = m->ca[i] < 0 ? (int)(-m->ca[i] * w / 50) : 0;
    dt_text(18, r + 7, &dt_font_small, T->text, DT_LEFT, m->items[i].label);
    dt_rect(x0, r + 4, w, 20, T->panel);
    if (v > w) v = w;
    if (m->items[i].value[0] != '-' && v > 0) dt_rect(x0, r + 4, v, 20, m->ca[i] <= -30 ? T->good : m->ca[i] <= -20 ? T->accent : T->warn);
  }
  dt_vline(x0 + w * 20 / 50, y, m->n_items * 29, 1, T->muted);
  dt_vline(x0 + w * 30 / 50, y, m->n_items * 29, 1, T->strong);
  dt_text(18, y + m->n_items * 29 + 8, &dt_font_small, T->para, DT_LEFT, "Od 30 dB dławik jest dobry, od 20 dB wystarczający.");
  soft_keys(m);
}

// Logo przy wlaczeniu: znak, a pod nim krzywa SWR z dolkiem (stad DipStick)
void dt_splash_build(const char *version, int theme) {
  T = &dt_themes[theme < DT_THEME_COUNT ? theme : 0];
  dt_gfx_begin(T->bg);
  for (int i = 0; i < 5; i++) dt_hline(20, 60 + i * 40, DT_W - 40, 1, T->rule);
  for (int i = 0; i < 8; i++) dt_vline(20 + i * 40, 60, 161, 1, T->rule);
  int16_t xy[2 * 36];
  for (int i = 0; i < 36; i++) {
    int d = i * 8 - 140;
    xy[2 * i] = 20 + i * 8;
    xy[2 * i + 1] = 210 - 140 * d * d / (d * d + 1400);
  }
  dt_polyline(xy, 36, 4, T->accent);
  dt_rect(155, 205, 10, 10, T->good);
  dt_text(DT_W / 2, 232, &dt_font_huge, T->strong, DT_CENTER, "SQ7ACP");
  dt_rect(20, 322, DT_W - 40, 3, T->accent);
  dt_text(DT_W / 2, 338, &dt_font_big, T->accent_text, DT_CENTER, "NanoVNA DipStick PL");
  dt_text(DT_W / 2, 368, &dt_font_body, T->text, DT_CENTER, version);
  dt_text(DT_W / 2, 446, &dt_font_small, T->muted, DT_CENTER, "na bazie DipStick, Dude Tested and Friends");
}
