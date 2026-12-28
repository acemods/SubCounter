// ════════════════════════════════════════════════════════════════════════════
//  Claude usage: how much of the 5-hour session and weekly limits are used
// ════════════════════════════════════════════════════════════════════════════
// The numbers come from Home Assistant, which gets them from a Claude usage integration
// (for example "Claude Usage" from HACS). The board never sees your Claude sign-in: it only
// reads the sensors, with the same Home Assistant token as the room readings.

// "2026-12-10T15:00:00.123+00:00" / "...Z" -> seconds since 1970 (UTC)
static long clDaysFromCivil(int y, int m, int d) {
  y -= m <= 2;
  long era = (y >= 0 ? y : y - 399) / 400;
  unsigned yoe = (unsigned)(y - era * 400);
  unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (long)doe - 719468;
}
time_t clParseTime(const String &s, const String &unit) {
  if (!s.length() || s == "unknown" || s == "unavailable") return 0;
  int Y, Mo, D, h, mi, se = 0;
  if (s.length() >= 16 && s[4] == '-' && sscanf(s.c_str(), "%d-%d-%d%*c%d:%d:%d", &Y, &Mo, &D, &h, &mi, &se) >= 5) {
    long t = clDaysFromCivil(Y, Mo, D) * 86400L + h * 3600L + mi * 60L + se;
    int k = 16; while (k < (int)s.length() && s[k] != '+' && s[k] != '-' && s[k] != 'Z') k++;   // time zone
    if (k < (int)s.length() && s[k] != 'Z') {
      int oh = 0, om = 0; sscanf(s.c_str() + k + 1, "%d:%d", &oh, &om);
      long off = oh * 3600L + om * 60L; t -= s[k] == '-' ? -off : off;
    }
    return (time_t)t;
  }
  // a countdown written out: "6d 5h", "1h", "2h 14m", "45m"
  { long secs = 0; bool any = false; const char *q = s.c_str();
    while (*q) {
      while (*q == ' ') q++;
      char *e; long n = strtol(q, &e, 10); if (e == q) break;
      while (*e == ' ') e++;
      long mul = *e == 'd' ? 86400 : *e == 'h' ? 3600 : *e == 'm' ? 60 : *e == 's' ? 1 : 0;
      if (!mul) break;
      secs += n * mul; any = true; q = e;
      while (*q && *q != ' ' && !isdigit((unsigned char)*q)) q++;   // skip the rest of "days", "min"...
    }
    if (any && !*q) return nowT() + (time_t)secs; }
  float v = haNum(s.c_str()); if (isnan(v)) return 0;    // some integrations give "minutes until reset" instead
  String u = unit; u.toLowerCase();
  if (u.startsWith("min")) return nowT() + (time_t)(v * 60);
  if (u == "h" || u.startsWith("hour")) return nowT() + (time_t)(v * 3600);
  if (u == "d" || u.startsWith("day")) return nowT() + (time_t)(v * 86400);
  if (u == "s" || u.startsWith("sec")) return nowT() + (time_t)v;
  if (v > 1e9) return (time_t)v;
  return 0;
}

// Called by the network task (holding the data lock) with service p's four sensors: state, unit,
// "resets_at" attribute and HTTP code
void aiStore(int p, const String *st, const String *unit, const String *rat, const int *code) {
  AiProv &a = ai[p];
  bool got = false;
  for (int w = 0; w < 2; w++) {
    if (!a.e[w].length() || code[w] != 200) continue;
    float v = haNum(st[w].c_str());
    a.v[w] = isnan(v) ? NAN : (a.left ? 100.0f - v : v);       // always kept as "% used"
    got = true;
    if (!a.e[2 + w].length() && rat[w].length()) a.r[w] = clParseTime(rat[w], "");   // no reset sensor: use the % sensor's own
  }
  for (int w = 0; w < 2; w++) {
    if (!a.e[2 + w].length() || code[2 + w] != 200) continue;
    time_t t = rat[2 + w].length() ? clParseTime(rat[2 + w], "") : 0;   // a countdown sensor keeps its exact time in resets_at
    if (!t) t = clParseTime(st[2 + w], unit[2 + w]);
    a.r[w] = t;
  }
  if (!got) return;
  a.at = millis();
  // a pop-up (and phone notification) when a limit passes 80% and again at 95%
  for (int w = 0; w < 2; w++) {
    if (isnan(a.v[w])) continue;
    int lv = a.v[w] >= 95 ? 2 : (a.v[w] >= 80 ? 1 : 0);
    if (a.level[w] >= 0 && lv > a.level[w] && (cfgClAlert || (cfgNtfy.length() && (cfgNtfyMask & 64))))   // not for the first reading
      addAlert(Alert{ A_CLAUDE, p * 2 + w, -1, (long)lroundf(a.v[w]), lv == 2 ? 95L : 80L });
    a.level[w] = lv;
  }
}

bool aiFresh(int p) { return ai[p].at && millis() - ai[p].at < 15UL * 60000UL; }
uint16_t clColour(float pct) { return pct >= 95 ? C_RED : (pct >= 80 ? C_GOLD : C_GREEN); }

// "resets in 2 h 14 m", "resets in 45 m", "resets Mon 09:00"
String clResetText(time_t r) {
  if (!r || !timeValid()) return "";
  long left = (long)(r - nowT());
  if (left <= 0) return "resetting now";
  if (left < 3600) return "resets in " + String((left + 59) / 60) + " m";
  if (left < 24 * 3600L) return "resets in " + String(left / 3600) + " h " + String((left % 3600) / 60) + " m";
  struct tm lt; localtime_r(&r, &lt);
  const char *dn[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
  char b[24]; snprintf(b, sizeof(b), "resets %s %02d:%02d", dn[lt.tm_wday], lt.tm_hour, lt.tm_min);
  return b;
}
static void ftAt(int cx, int y, const String &t, const uint8_t *f, uint16_t c) { ft(cx - tw(t, f) / 2, y, t, f, c); }

// a 270-degree arc, open at the bottom (Arduino_GFX counts degrees clockwise from 3 o'clock)
static void clArc(int cx, int cy, int r1, int r2, float a0, float a1, uint16_t col) {
  if (a1 <= a0) return;
  if (a1 <= 360) { gfx->fillArc(cx, cy, r1, r2, a0, a1, col); return; }
  if (a0 < 360) gfx->fillArc(cx, cy, r1, r2, a0, 359.99f, col);
  gfx->fillArc(cx, cy, r1, r2, max(a0, 360.0f) - 360, a1 - 360, col);
}
void clGauge(int cx, int cy, int r, float pct, const char *label, time_t reset, bool fresh) {
  const float A0 = 135, SW = 270;
  clArc(cx, cy, r, r - 11, A0, A0 + SW, 0x2104);
  uint16_t col = fresh && !isnan(pct) ? clColour(pct) : C_DKGREY;
  if (!isnan(pct)) clArc(cx, cy, r, r - 11, A0, A0 + SW * constrain(pct, 0.0f, 100.0f) / 100.0f, col);
  String v = isnan(pct) ? String("--") : String(lroundf(pct));
  int vw = tw(v, F_N24), pw = tw("%", F_S);
  ft(cx - (vw + pw + 2) / 2, cy + 9, v, F_N24, fresh ? C_WHITE : C_GREY);
  ft(cx - (vw + pw + 2) / 2 + vw + 2, cy + 9, "%", F_S, fresh ? C_WHITE : C_GREY);
  ftAt(cx, cy + r - 4, label, F_S, C_GREY);
  String rs = clResetText(reset);
  if (rs.length()) ftAt(cx, cy + r + 16, rs, F_XS2, C_GREY);
}

void drawClaudeIcon(int cx, int cy) {            // a little gauge
  clArc(cx, cy + 4, 28, 20, 135, 405, 0x3186);
  clArc(cx, cy + 4, 28, 20, 135, 300, C_CLAUDE);
  float a = 300 * DEG_TO_RAD;
  gfx->drawLine(cx, cy + 4, cx + cosf(a) * 17, cy + 4 + sinf(a) * 17, C_WHITE);
  gfx->drawLine(cx + 1, cy + 4, cx + 1 + cosf(a) * 17, cy + 4 + sinf(a) * 17, C_WHITE);
  gfx->fillCircle(cx, cy + 4, 4, C_WHITE);
}

// One service, one limit, as a row: "5 hours   63%" over a bar, with the reset time under it
static void aiBar(int x, int w, int y, float pct, const char *label, time_t reset, bool fresh) {
  ft(x, y + 16, label, F_S, C_GREY);
  String v = isnan(pct) ? String("--") : String(lroundf(pct)) + "%";
  ftR(x + w, y + 18, v, F_M, fresh && !isnan(pct) ? C_WHITE : C_GREY);
  gfx->fillRoundRect(x, y + 24, w, 8, 4, 0x2104);
  if (!isnan(pct) && pct > 0) gfx->fillRoundRect(x, y + 24, max(8, (int)(w * constrain(pct, 0.0f, 100.0f) / 100.0f)), 8, 4, fresh ? clColour(pct) : C_DKGREY);
  String rs = clResetText(reset);
  if (rs.length()) ft(x, y + 46, rs, F_XS2, C_GREY);
}

void drawClaude() {
  gfx->fillScreen(C_BG);
  int on[AI_N], n = 0; for (int p = 0; p < AI_N; p++) if (aiOn(p)) on[n++] = p;
  if (!n) {
    drawClaudeIcon(160, 52);
    ftC(108, "AI usage", F_M, C_WHITE, gfx->width());
    ftC(134, "Add the Claude or Codex usage sensors on", F_S, C_GREY, gfx->width());
    ftC(154, "the settings page, under Home Assistant", F_S, C_GREY, gfx->width());
    return;
  }
  bool anyAt = false; for (int k = 0; k < n; k++) if (ai[on[k]].at) anyAt = true;
  if (!anyAt) {
    ft(8, 22, n == 1 ? String(ai[on[0]].name) + " usage" : String("AI usage"), F_M, n == 1 ? ai[on[0]].col : C_GOLD);
    ftC(96, haErr.length() ? "Can't get the readings" : "Asking Home Assistant...", F_M, haErr.length() ? C_RED : C_GREY);
    if (haErr.length()) ftC(124, fit(haErr, F_S, RIGHT_EDGE - 4), F_S, C_GREY);
    return;
  }
  if (n == 1) {                                          // one service: two big gauges
    AiProv &a = ai[on[0]]; bool fresh = aiFresh(on[0]);
    ft(8, 22, String(a.name) + " usage", F_M, a.col);
    if (!fresh) ftR(RIGHT_EDGE, 22, a.at ? "old reading" : "no reading yet", F_S, C_RED);
    bool two = a.e[0].length() && a.e[1].length();
    if (two) { clGauge(84, 88, 52, a.v[0], "5 hours", a.r[0], fresh); clGauge(236, 88, 52, a.v[1], "this week", a.r[1], fresh); }
    else if (a.e[0].length()) clGauge(160, 88, 52, a.v[0], "5 hours", a.r[0], fresh);
    else clGauge(160, 88, 52, a.v[1], "this week", a.r[1], fresh);
    return;
  }
  // both services: a block each, 5-hour on the left and the week on the right
  for (int k = 0; k < n; k++) {
    AiProv &a = ai[on[k]]; bool fresh = aiFresh(on[k]);
    int y = 2 + k * 86;
    ft(10, y + 16, a.name, F_M, a.col);
    if (!fresh) ftR(RIGHT_EDGE, y + 16, a.at ? "old reading" : "no reading yet", F_XS2, C_RED);
    if (a.e[0].length() && a.e[1].length()) { aiBar(10, 140, y + 18, a.v[0], "5 hours", a.r[0], fresh); aiBar(166, RIGHT_EDGE - 166, y + 18, a.v[1], "week", a.r[1], fresh); }
    else if (a.e[0].length()) aiBar(10, RIGHT_EDGE - 10, y + 18, a.v[0], "5 hours", a.r[0], fresh);
    else aiBar(10, RIGHT_EDGE - 10, y + 18, a.v[1], "this week", a.r[1], fresh);
    if (k == 0) gfx->drawFastHLine(10, 86, RIGHT_EDGE - 10, 0x2104);
  }
}

// For the idle clock, one line per service: "Claude 42%  -  week 18%"
int aiClockLines(String *out, uint16_t *col) {
  if (!cfgClClock) return 0;
  int n = 0;
  for (int p = 0; p < AI_N; p++) {
    AiProv &a = ai[p];
    if (!aiOn(p) || !aiFresh(p)) continue;
    String s = a.name;
    if (!isnan(a.v[0])) s += " " + String(lroundf(a.v[0])) + "%";
    if (!isnan(a.v[1])) s += String(isnan(a.v[0]) ? " week " : "  -  week ") + String(lroundf(a.v[1])) + "%";
    out[n] = s; col[n++] = a.col;
  }
  return n;
}

// The pop-up when a limit passes 80% / 95%. which = service * 2 + (0 5-hour, 1 week)
void showClaudeAlert(int which, int level, int pct) {
  if (!cfgClAlert) return;
  AiProv &a = ai[constrain(which / 2, 0, AI_N - 1)]; int w = which % 2;
  uint16_t col = level >= 95 ? C_RED : C_GOLD;
  for (int i = 0; i < 4; i++) { gfx->fillScreen(i % 2 ? C_BG : col); delay(110); }
  gfx->fillScreen(C_BG);
  String head = String(a.name) + " USAGE"; head.toUpperCase();
  ftC(30, head, F_M, a.col, gfx->width());
  String m = String(pct) + "%";
  ftC(100, m, numFont(m, gfx->width() - 20), col, gfx->width());
  ftC(130, w == 0 ? "of your 5-hour limit" : "of your weekly limit", F_M, C_WHITE, gfx->width());
  String rs = clResetText(a.r[w]);
  if (rs.length()) ftC(160, rs, F_S, C_GREY, gfx->width());
  waitShowing(ALERT_MS);
}
