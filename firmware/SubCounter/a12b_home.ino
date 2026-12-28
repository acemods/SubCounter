// ════════════════════════════════════════════════════════════════════════════
//  Home: room temperature and humidity from Home Assistant
// ════════════════════════════════════════════════════════════════════════════
// The board asks Home Assistant's REST API for each chosen sensor once a minute:
//   GET <address>/api/states/sensor.xxx   with   Authorization: Bearer <long-lived token>
// Any sensor HA knows (Matter, Zigbee, Thread, ESPHome...) works the same way.
int homeCard = 0;                                // page of rooms (3 a page)
#define HA_PER_PAGE 3

int homePages() { return max(1, (haN + HA_PER_PAGE - 1) / HA_PER_PAGE); }

// "192.168.1.20:8123/" -> "http://192.168.1.20:8123"
String haBase(String u) {
  u.trim();
  if (u.length() && u.indexOf("://") < 0) u = "http://" + u;
  while (u.endsWith("/")) u.remove(u.length() - 1);
  return u;
}
// true if the address names a port ("http://x:8123")
bool haHasPort(const String &base) {
  int s = base.indexOf("://"); s = s < 0 ? 0 : s + 3;
  int slash = base.indexOf('/', s);
  String host = slash < 0 ? base.substring(s) : base.substring(s, slash);
  return host.indexOf(':') >= 0;
}
String haCodeText(int code) {
  if (code == 401 || code == 403) return "Home Assistant didn't accept the token (" + String(code) + ")";
  if (code == 404) return "That address answered, but not as Home Assistant (404)";
  if (code < 0) return "Can't reach Home Assistant";
  return "Home Assistant error " + String(code);
}
float haNum(const char *s) {                      // "21.4" -> 21.4; "unavailable" / "unknown" -> NAN
  if (!s || !*s) return NAN;
  char *e; float v = strtof(s, &e);
  return e == s ? NAN : v;
}

volatile bool netHaRefreshed = false;

// ── History: one small file per room, a reading every 10 minutes, kept 31 days ──
// Named after the room's sensors, so renaming a room keeps its history and changing
// its sensors starts a new one. 8 bytes a reading: about 36 KB a room for 31 days.
struct HaSample { uint32_t t; int16_t t10; uint16_t h10; };   // tenths of a degree / of a %; NA = no reading
#define HA_NA_T  INT16_MIN
#define HA_NA_H  0xFFFF
#define HA_HIST_AGE (31L * 86400L)
#define HA_REC_EVERY 600
String haHistPath(const HaRoom &r) {
  uint32_t h = 2166136261UL; String k = r.tEnt + "|" + r.hEnt;
  for (size_t i = 0; i < k.length(); i++) { h ^= (uint8_t)k[i]; h *= 16777619UL; }
  char b[20]; snprintf(b, sizeof(b), "/ha_%08lx.bin", (unsigned long)h); return b;
}
// Files of rooms that have been removed or changed: delete them (once after start-up)
void haCleanFiles() {
  if (!fsOk) return;
  File dir = LittleFS.open("/"); if (!dir) return;
  String gone[12]; int ng = 0;
  for (File f = dir.openNextFile(); f && ng < 12; f = dir.openNextFile()) {
    String n = f.name(); if (!n.startsWith("/")) n = "/" + n; f.close();
    if (!n.startsWith("/ha_") || !n.endsWith(".bin")) continue;
    bool keep = false; for (int i = 0; i < haN; i++) if (haHistPath(haRoom[i]) == n) keep = true;
    if (!keep) gone[ng++] = n;
  }
  dir.close();
  for (int k = 0; k < ng; k++) LittleFS.remove(gone[k]);
}
time_t haLastRec = 0;
// add one reading to a history file; when trim is set, also drop readings older than 31 days
void haAppend(const String &p, const HaSample &smp, time_t now, bool trim) {
  File f = LittleFS.open(p, "a"); if (!f) return;
  f.write((uint8_t *)&smp, sizeof(smp)); f.close();
  if (!trim) return;
  File rf = LittleFS.open(p, "r"); HaSample first; bool old = false;
  if (rf) { old = rf.read((uint8_t *)&first, sizeof(first)) == sizeof(first) && now - (time_t)first.t > HA_HIST_AGE + 86400; rf.close(); }
  if (!old) return;
  File in = LittleFS.open(p, "r"), out = LittleFS.open("/hatmp.bin", "w"); HaSample q;
  while (in && out && in.read((uint8_t *)&q, sizeof(q)) == sizeof(q)) if (now - (time_t)q.t <= HA_HIST_AGE) out.write((uint8_t *)&q, sizeof(q));
  if (in) in.close(); if (out) out.close();
  LittleFS.remove(p); LittleFS.rename("/hatmp.bin", p);
}
// Runs on the network task holding the data lock. It copies the readings, then lets go of the
// lock while it writes the files, so the screen and web pages don't wait for the storage.
void haRecord() {
  if (!fsOk || !timeValid()) return;
  time_t now = nowT();
  if (haLastRec && now - haLastRec < HA_REC_EVERY) return;
  haLastRec = now;
  String path[HA_MAX + AI_N]; HaSample smp[HA_MAX + AI_N]; int n = 0;
  for (int i = 0; i < haN; i++) {
    HaRoom &r = haRoom[i];
    if (!r.at || millis() - r.at > 120000UL) continue;          // nothing fresh from this room
    HaSample x = { (uint32_t)now, isnan(r.t) || !r.tEnt.length() ? (int16_t)HA_NA_T : (int16_t)lroundf(r.t * 10),
                   isnan(r.h) || !r.hEnt.length() ? (uint16_t)HA_NA_H : (uint16_t)lroundf(r.h * 10) };
    if (x.t10 == HA_NA_T && x.h10 == HA_NA_H) continue;
    path[n] = haHistPath(r); smp[n++] = x;
  }
  for (int p = 0; p < AI_N; p++) {                // AI usage: 5-hour % in t10, weekly % in h10
    AiProv &a = ai[p];
    if (!aiOn(p) || !a.at || millis() - a.at > 120000UL || (isnan(a.v[0]) && isnan(a.v[1]))) continue;
    HaSample x = { (uint32_t)now, isnan(a.v[0]) ? (int16_t)HA_NA_T : (int16_t)lroundf(a.v[0] * 10), isnan(a.v[1]) ? (uint16_t)HA_NA_H : (uint16_t)lroundf(a.v[1] * 10) };
    path[n] = a.hist; smp[n++] = x;
  }
  static bool cleaned = false; bool clean = !cleaned; cleaned = true;
  static time_t lastTrim = 0; bool trim = !lastTrim || now - lastTrim > 86400; if (trim) lastTrim = now;   // old readings: once a day
  NetIO io;
  if (clean) haCleanFiles();
  for (int k = 0; k < n; k++) haAppend(path[k], smp[k], now, trim);
}

void aiStore(int p, const String *st, const String *unit, const String *rat, const int *code);
#define HA_POLL_MAX (HA_MAX * 2 + AI_N * 4)
void haPoll() {
  if (!haOn()) return;
  String base = haBase(cfgHaUrl), auth = "Bearer " + cfgHaToken;
  bool tls = base.startsWith("https://");
  String ent[HA_POLL_MAX], st[HA_POLL_MAX], unit[HA_POLL_MAX], rat[HA_POLL_MAX]; int code[HA_POLL_MAX]; int nj = 0;
  for (int i = 0; i < haN; i++) { ent[nj++] = haRoom[i].tEnt; ent[nj++] = haRoom[i].hEnt; }
  int cl0 = nj;                                   // then four sensors for each AI service (any may be blank)
  for (int p = 0; p < AI_N; p++) for (int k = 0; k < 4; k++) ent[nj++] = aiOn(p) ? ai[p].e[k] : String("");
  for (int j = 0; j < nj; j++) code[j] = 0;
  JsonDocument filter; filter["state"] = true; filter["attributes"]["unit_of_measurement"] = true; filter["attributes"]["resets_at"] = true;
  {
    NetIO io;                                    // the screen and web pages keep going while we wait
    WiFiClient plain; WiFiClientSecure sec; if (tls) sec.setInsecure();
    HTTPClient http; http.setReuse(true); http.setTimeout(4000); http.setConnectTimeout(3000);
    for (int j = 0; j < nj; j++) {
      if (!ent[j].length()) continue;
      if (!http.begin(tls ? (NetworkClient &)sec : (NetworkClient &)plain, base + "/api/states/" + ent[j])) { code[j] = -1; break; }
      http.addHeader("Authorization", auth);
      code[j] = http.GET();
      if (code[j] == 200) {
        String body = http.getString();
        JsonDocument d;
        if (!deserializeJson(d, body, DeserializationOption::Filter(filter))) {
          st[j] = String((const char *)(d["state"] | ""));
          unit[j] = String((const char *)(d["attributes"]["unit_of_measurement"] | ""));
          rat[j] = String((const char *)(d["attributes"]["resets_at"] | ""));   // Codex-LB Rates keeps the exact reset time here
        }
      }
      http.end();
      if (code[j] < 0 || code[j] == 401 || code[j] == 403) break;   // no point asking for the rest
    }
  }
  // back holding the data lock: store the results
  String err; bool any = false;
  for (int i = 0; i < haN; i++) {
    for (int w = 0; w < 2; w++) {
      int j = 2 * i + w;
      if (!ent[j].length()) continue;
      if (code[j] == 200) {
        any = true; haRoom[i].at = millis();
        float v = haNum(st[j].c_str());
        if (w == 0) { haRoom[i].t = v; haRoom[i].unit = unit[j]; } else haRoom[i].h = v;
      } else if (!err.length() && code[j] != 0) err = code[j] == 404 ? "Sensor not found: " + ent[j] : haCodeText(code[j]);
    }
  }
  for (int j = cl0; j < nj; j++)
    if (ent[j].length() && code[j] != 200 && code[j] != 0 && !err.length()) err = code[j] == 404 ? "Sensor not found: " + ent[j] : haCodeText(code[j]);
  for (int p = 0; p < AI_N; p++) if (aiOn(p)) { int o = cl0 + 4 * p; aiStore(p, st + o, unit + o, rat + o, code + o); if (ai[p].at && millis() - ai[p].at < 5000) any = true; }
  haErr = err;
  if (any) { haOkAt = millis(); haRecord(); }
  netHaRefreshed = true;
}

// ── On the screen ───────────────────────────────────────────────────────────
void drawHaIcon(int cx, int cy) {                // a house with a thermometer in it
  gfx->fillTriangle(cx - 30, cy - 4, cx, cy - 30, cx + 30, cy - 4, C_HA);
  gfx->fillRect(cx - 22, cy - 6, 44, 32, C_HA);
  gfx->fillRoundRect(cx - 4, cy - 18, 8, 28, 4, C_WHITE);
  gfx->fillCircle(cx, cy + 14, 7, C_WHITE);
  gfx->fillCircle(cx, cy + 14, 4, C_RED);
  gfx->fillRect(cx - 1, cy - 6, 3, 18, C_RED);
}
void drawDrop(int cx, int cy, int r, uint16_t col) {
  gfx->fillCircle(cx, cy + r / 2, r, col);
  gfx->fillTriangle(cx - r, cy + r / 2, cx + r, cy + r / 2, cx, cy - r * 3 / 2, col);
}
String haTemp(float t) { if (isnan(t)) return "--"; char b[12]; snprintf(b, sizeof(b), "%.1f", t); return b; }
String haHum(float h) { if (isnan(h)) return "--%"; return String(lroundf(h)) + "%"; }
bool haStale(const HaRoom &r) { return !r.at || millis() - r.at > 15UL * 60000UL; }

void drawHome() {
  gfx->fillScreen(C_BG);
  if (!cfgHaUrl.length() || !cfgHaToken.length() || !haN) {
    drawHaIcon(160, 56);
    ftC(116, "Home", F_M, C_WHITE, gfx->width());
    ftC(140, "Add Home Assistant on the", F_S, C_GREY, gfx->width());
    ftC(160, "settings page", F_S, C_GREY, gfx->width());
    return;
  }
  homeCard = constrain(homeCard, 0, homePages() - 1);
  ft(8, 22, "Home", F_M, C_GOLD);
  if (wx.ok) ftR(RIGHT_EDGE, 22, "Outside " + String(lroundf(wx.temp)) + "\xC2\xB0", F_S, C_GREY);
  gfx->drawFastHLine(8, 31, RIGHT_EDGE - 8, C_DKGREY);
  bool anyData = false; for (int i = 0; i < haN; i++) if (haRoom[i].at) anyData = true;
  if (!anyData) {
    ftC(92, haErr.length() ? "Can't get the readings" : "Asking Home Assistant...", F_M, haErr.length() ? C_RED : C_GREY);
    if (haErr.length()) { ftC(122, fit(haErr, F_S, RIGHT_EDGE - 4), F_S, C_GREY); ftC(146, "Check Home Assistant in settings", F_S, C_DKGREY); }
    return;
  }
  int first = homeCard * HA_PER_PAGE, n = min(HA_PER_PAGE, haN - first);
  bool big = haN <= 2;                                   // one or two rooms: bigger numbers
  int rowH = big ? 66 : 45, y0 = 34 + (big && haN == 1 ? 33 : 0);
  for (int k = 0; k < n; k++) {
    HaRoom &r = haRoom[first + k];
    int y = y0 + k * rowH;
    bool old = haStale(r);
    uint16_t tc = old ? C_DKGREY : C_WHITE, hc = old ? C_DKGREY : C_BLUE;
    int base = y + (big ? 44 : 32);
    ft(10, base - (big ? 6 : 0), fit(r.name, F_M, big ? 122 : 128), F_M, old ? C_GREY : C_WHITE);
    // humidity on the right, temperature just left of it
    String hs = r.hEnt.length() ? haHum(r.h) : String("");
    int hx = RIGHT_EDGE;
    if (hs.length()) { ftR(hx, base, hs, F_M, hc); int hw = tw(hs, F_M); drawDrop(hx - hw - 9, base - 9, 5, hc); hx -= hw + 22; }
    if (r.tEnt.length()) {
      String ts = haTemp(r.t);
      const uint8_t *nf = big ? F_N32 : F_N24;
      int degW = tw("\xC2\xB0", F_M);
      ft(hx - degW, base - (big ? 20 : 12), "\xC2\xB0", F_M, tc);
      ftR(hx - degW - 1, base, ts, nf, tc);
    }
    if (k < n - 1) gfx->drawFastHLine(10, y + rowH - 1, RIGHT_EDGE - 10, 0x2104);
  }
  if (homePages() > 1) {                                  // page dots on the right, like Weather
    int x = gfx->width() - 7, yd = 100 - (homePages() - 1) * 7;
    for (int p = 0; p < homePages(); p++)
      if (p == homeCard) gfx->fillCircle(x, yd + p * 14, 3, C_WHITE); else gfx->drawCircle(x, yd + p * 14, 3, C_DKGREY);
  }
  if (haErr.length()) { gfx->fillRect(0, 158, RIGHT_EDGE + 4, 14, C_BG); ft(10, 170, fit(haErr, F_XS2, RIGHT_EDGE - 10), F_XS2, C_RED); }
}

// The idle clock's bottom line, split into groups that each fit the screen: they take turns
// every few seconds, so every room gets shown however many there are.
int haClockGroups(String *out, int maxOut, int width) {
  if (!cfgHaClock || !haOn()) return 0;
  int n = 0; String cur;
  for (int i = 0; i < haN && n < maxOut; i++) {
    HaRoom &r = haRoom[i];
    if (!r.at || haStale(r)) continue;
    String one = r.name;
    if (r.tEnt.length() && !isnan(r.t)) one += " " + haTemp(r.t) + "\xC2\xB0";
    if (r.hEnt.length() && !isnan(r.h)) one += " " + haHum(r.h);
    String joined = cur.length() ? cur + "  -  " + one : one;
    if (cur.length() && tw(joined, F_S) > width) { out[n++] = cur; cur = one; }
    else cur = joined;
  }
  if (cur.length() && n < maxOut) out[n++] = cur;
  return n;
}

// One line for the idle clock: "Lounge 21.4° 48%  ·  Bedroom 19.0° 55%"
String haClockLine() {
  if (!cfgHaClock || !haOn()) return "";
  String s;
  for (int i = 0; i < haN; i++) {
    HaRoom &r = haRoom[i];
    if (!r.at || haStale(r)) continue;
    String one = r.name;
    if (r.tEnt.length() && !isnan(r.t)) one += " " + haTemp(r.t) + "\xC2\xB0";
    if (r.hEnt.length() && !isnan(r.h)) one += " " + haHum(r.h);
    s += (s.length() ? "  -  " : "") + one;
  }
  return s;
}

// The settings page's script for Find sensors, the tick-list and the room rows
const char HA_JS[] PROGMEM = R"JS(<script>
let HAS=[];
const haRows=()=>[...document.querySelectorAll('.har')],haVals=r=>[...r.querySelectorAll('input,select')],haEmpty=r=>!haVals(r).some(i=>i.value);
function haMsg(t){document.getElementById('hamsg').textContent=t}
function haMore(){const r=haRows().find(r=>r.style.display=='none');if(!r){haMsg('That\'s the most rooms the board can show. Remove one first.');return}r.style.display='';r.querySelector('.nm').focus()}
function haClear(r){haVals(r).forEach(i=>i.value='');r.style.display='none'}
function haDel(b){haClear(b.closest('.har'));if(!haRows().some(r=>r.style.display!='none'))haRows()[0].style.display='';haList()}
function haGroups(){const g={};for(const x of HAS){if(x.c!='t'&&x.c!='h')continue;const k=x.e.replace(/_(temperature|humidity)(_\d+)?$/,'$2');if(!g[k])g[k]={n:x.n.replace(/ (temperature|humidity)$/i,'')};g[k][x.c]=x}
 const L=Object.values(g),seen={};for(const v of L){const c=seen[v.n]=(seen[v.n]||0)+1;if(c>1)v.n+=' '+c}return L}
function haUsed(){return new Set(haRows().flatMap(r=>[...r.querySelectorAll('[data-e]')].map(i=>i.value)).filter(Boolean))}
function haSel(r){r.querySelectorAll('[data-e]').forEach(i=>{if(i.tagName=='SELECT')return;const c=i.dataset.e,s=document.createElement('select');s.name=i.name;s.dataset.e=c;
 s.append(new Option({t:'No temperature sensor',h:'No humidity sensor'}[c]||'None',''));const list=HAS.filter(x=>x.c==c);
 if(i.value&&!list.some(x=>x.e==i.value))s.append(new Option(i.value+' (not in Home Assistant now)',i.value));
 for(const x of list)s.append(new Option((c=='r'||c=='R'?x.v.slice(0,16).replace('T',' '):x.v+(x.u||''))+'  ·  '+x.e.replace(/^sensor\./,''),x.e));s.value=i.value;s.onchange=haList;i.replaceWith(s)})}
function haList(){const box=document.getElementById('halist');box.textContent='';if(!HAS.length)return;const used=haUsed();
 const hd=document.createElement('label');hd.textContent='Sensors in Home Assistant (tick to show on the board)';box.append(hd);
 for(const g of haGroups()){const l=document.createElement('label');l.className='hal';const cb=document.createElement('input');cb.type='checkbox';
  cb.checked=[g.t,g.h].some(x=>x&&used.has(x.e));cb.onchange=()=>haTick(g,cb.checked);
  const v=document.createElement('span');v.className='hav';v.textContent=[g.t?g.t.v+(g.t.u||''):'',g.h?g.h.v+(g.h.u||''):''].filter(Boolean).join(' · ');
  const room=haRows().find(r=>[...r.querySelectorAll('[data-e]')].some(i=>i.value&&[g.t&&g.t.e,g.h&&g.h.e].includes(i.value))),nm=document.createElement('span');
  nm.textContent=room?room.querySelector('.nm').value||g.n:g.n;if(room&&nm.textContent!=g.n){const d=document.createElement('small');d.style.cssText='display:block;margin:0;color:#8d8d95';d.textContent=g.n;nm.append(d)}
  l.append(cb,nm,v);box.append(l)}}
function haTick(g,on){const rows=haRows();
 if(on){const r=rows.find(r=>haEmpty(r));if(!r){haMsg('All the rooms are used. Untick or remove one first.');haList();return}
  const names=rows.map(x=>x.querySelector('.nm').value);let n=g.n,c=2;while(names.includes(n))n=g.n+' '+c++;
  r.querySelector('.nm').value=n;r.querySelector('[data-e=t]').value=g.t?g.t.e:'';r.querySelector('[data-e=h]').value=g.h?g.h.e:'';r.style.display=''}
 else for(const r of rows){const t=r.querySelector('[data-e=t]').value,h=r.querySelector('[data-e=h]').value;if((g.t&&t==g.t.e)||(g.h&&h==g.h.e))haClear(r)}
 if(!rows.some(r=>r.style.display!='none'))rows[0].style.display='';
 haList()}
// AI usage: turn each service's four boxes into lists of its sensors and pick the likely ones
function clFill(){let msg='',found=0;
 for(const [id,cu,cr,keys] of [['clbox','u','r',['cls','clw','clsr','clwr']],['cxbox','U','R',['cx5','cxw','cx5r','cxwr']]]){
  const box=document.getElementById(id);if(!box)continue;const n=HAS.filter(x=>x.c==cu||x.c==cr).length;if(!n)continue;found+=n;haSel(box);let picked=0;
  const g=k=>box.querySelector('[name='+k+']'),txt=x=>(x.e+' '+x.n).toLowerCase();
  // Claude: skip per-model and extra-usage sensors. Codex: prefer "% left" sensors (the board turns them into % used)
  const other=/sonnet|opus|fable|haiku|design|extra|credit|limit_usage$/,week=/week|7.?d|seven|secondary/,five=/5.?h|five|hour|primary|session/;
  const pick=(sel,c,re,not)=>{if(!sel||sel.value)return;let L=HAS.filter(x=>x.c==c&&re.test(txt(x))&&!(not&&not.test(txt(x))));
   const b=L.find(x=>!other.test(txt(x))&&!/used/.test(txt(x)))||L.find(x=>!other.test(txt(x)))||L[0];if(b){sel.value=b.e;picked++}};
  pick(g(keys[0]),cu,five,week);pick(g(keys[1]),cu,week);pick(g(keys[2]),cr,five,week);pick(g(keys[3]),cr,week);
  if(id=='cxbox'){const cb=document.querySelector('[name=cxleft]'),v=g('cx5').value||g('cxw').value;if(cb&&v)cb.checked=!/used/.test(v.toLowerCase())}
  msg+=` Found ${n} ${id=='clbox'?'Claude':'Codex'} usage sensor${n==1?'':'s'}`+(picked?` and picked ${picked} \u2013 check them`:'')+'.'}
 return found?msg:' No Claude or Codex usage sensors found (see Help under Claude usage).'}
function haFind(){const u=document.getElementById('haurl'),t=document.getElementById('hatoken');haMsg('Asking Home Assistant...');
 fetch('/ha/find',{method:'POST',body:new URLSearchParams({url:u.value,token:t.value})}).then(r=>r.json()).then(j=>{if(j.err){haMsg(j.err);return}
  if(j.url&&j.url!=u.value.replace(/\/+$/,''))u.value=j.url;HAS=j.s||[];haRows().forEach(haSel);
  let auto=0;if(!haUsed().size)for(const g of haGroups())if(g.t&&g.h&&haRows().some(haEmpty)){haTick(g,true);auto++}
  haList();const cl=clFill();
  haMsg(`Found ${j.nT} temperature and ${j.nH} humidity sensor${j.nH==1?'':'s'}`+(HAS.length<j.nT+j.nH+(j.nC||0)?` (listing the first ${HAS.length})`:'')+'. '+
   (auto?`Ticked ${auto} that have both temperature and humidity. `:'')+'Tick the ones you want, rename the rooms if you like, then press Save.'+cl)})
 .catch(()=>haMsg('No answer from the board.'))}
</script>)JS";

// ── Settings: "Find sensors" ────────────────────────────────────────────────
// Reads /api/states one entity at a time (a big house can have thousands of entities, far
// more than fits in memory at once) and keeps only temperature and humidity sensors.
int haFindAt(const String &base, const String &token, JsonArray out, int &nT, int &nH, int &nC) {
  bool tls = base.startsWith("https://");
  JsonDocument filter;
  filter["entity_id"] = true; filter["state"] = true;
  filter["attributes"]["device_class"] = true; filter["attributes"]["friendly_name"] = true; filter["attributes"]["unit_of_measurement"] = true; filter["attributes"]["resets_at"] = true;
  NetIO io;
  WiFiClient plain; WiFiClientSecure sec; if (tls) sec.setInsecure();
  HTTPClient http; http.useHTTP10(true);          // no chunked replies, so the stream is plain JSON
  http.setTimeout(6000); http.setConnectTimeout(4000);
  if (!http.begin(tls ? (NetworkClient &)sec : (NetworkClient &)plain, base + "/api/states")) return -1;
  http.addHeader("Authorization", "Bearer " + token);
  int code = http.GET();
  if (code == 200) {
    Stream &s = http.getStream();
    if (s.find("[")) {
      do {
        JsonDocument e;
        if (deserializeJson(e, s, DeserializationOption::Filter(filter))) break;
        String id = e["entity_id"] | "";
        String dc = e["attributes"]["device_class"] | "";
        if (!id.startsWith("sensor.")) continue;
        const char *c = nullptr;
        if (dc == "temperature") { c = "t"; nT++; }
        else if (dc == "humidity") { c = "h"; nH++; }
        else {                                        // AI usage sensors: a % or a reset time, with "claude" or "codex" in the name
          String nm = e["attributes"]["friendly_name"] | ""; nm.toLowerCase();
          bool isCl = id.indexOf("claude") >= 0 || nm.indexOf("claude") >= 0;
          String u = e["attributes"]["unit_of_measurement"] | "";
          bool isCx = !isCl && (id.indexOf("codex") >= 0 || nm.indexOf("codex") >= 0 || id.indexOf("chatgpt") >= 0 || nm.indexOf("chatgpt") >= 0);
          // Codex-LB Rates names its sensors after the account ("you@example.com Weekly remaining"), so also
          // spot them by what they are: a quota with a reset time, or a "<window> remaining/used" percentage
          if (!isCl && !isCx && dc != "battery") {
            bool hasReset = !e["attributes"]["resets_at"].isNull();
            bool quota = (nm.endsWith(" remaining") || nm.endsWith(" used") || id.endsWith("_remaining") || id.endsWith("_used") ||
                          nm.endsWith(" resets") || nm.endsWith(" reset") || id.endsWith("_resets") || id.endsWith("_reset")) &&
                         (nm.indexOf("week") >= 0 || nm.indexOf("5h") >= 0 || nm.indexOf("5-hour") >= 0 || nm.indexOf("hour") >= 0 ||
                          nm.indexOf("daily") >= 0 || nm.indexOf("primary") >= 0 || nm.indexOf("secondary") >= 0);
            isCx = hasReset || (quota && (u == "%" || nm.indexOf("reset") >= 0));
          }
          if (!isCl && !isCx) continue;
          bool rst = dc == "timestamp" || (isCx && (id.indexOf("reset") >= 0 || nm.indexOf("reset") >= 0) && id.indexOf("credit") < 0 && nm.indexOf("credit") < 0);
          if (rst) c = isCl ? "r" : "R"; else if (u == "%") c = isCl ? "u" : "U"; else continue;
          nC++;
        }
        if (out.size() >= 120) continue;
        JsonObject o = out.add<JsonObject>();
        o["e"] = id; o["c"] = c;
        o["n"] = String((const char *)(e["attributes"]["friendly_name"] | id.c_str()));
        o["v"] = String((const char *)(e["state"] | "")); o["u"] = String((const char *)(e["attributes"]["unit_of_measurement"] | ""));
      } while (s.findUntil(",", "]"));
    }
  }
  http.end();
  return code;
}

// /api/homehist?r=0&days=7 -> [[time, tenths of a degree or null, tenths of a % or null], ...]
// thinned to one reading per 10 min (1 day), 30 min (7 days) or 2 h (30 days)
void handleHomeHist() {
  int r = server.arg("r").toInt();
  int days = constrain(server.arg("days").toInt(), 1, 31);
  long bucket = days <= 1 ? 600 : (days <= 7 ? 1800 : 7200);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "application/json", "");
  server.sendContent("[");
  if (((r >= 0 && r < haN) || (r < 0 && -r <= AI_N)) && fsOk) {   // r=-1: Claude usage, -2: Codex
    File f = LittleFS.open(r < 0 ? String(ai[-r - 1].hist) : haHistPath(haRoom[r]), "r");
    if (f) {
      time_t from = nowT() - (time_t)days * 86400; long lastB = -1;
      String chunk; bool first = true; HaSample s;
      BufRd br(f);
      while (br.read(&s, sizeof(s))) {
        if ((time_t)s.t < from || (long)(s.t / bucket) == lastB) continue;
        lastB = s.t / bucket;
        chunk += (first ? "[" : ",[") + String(s.t) + "," + (s.t10 == HA_NA_T ? String("null") : String(s.t10)) + "," +
                 (s.h10 == HA_NA_H ? String("null") : String(s.h10)) + "]";
        first = false;
        if (chunk.length() > 2800) { if (!sendOrGiveUp(chunk)) break; chunk = ""; }
      }
      f.close();
      if (chunk.length()) server.sendContent(chunk);
    }
  }
  server.sendContent("]");
  server.sendContent("");
}

void handleHaFind() {
  if (!authed()) return;
  String base = haBase(server.arg("url"));
  String token = server.arg("token"); token.trim();
  if (!token.length()) token = cfgHaToken;
  JsonDocument doc;
  if (!base.length() || !token.length()) { doc["err"] = "Type the Home Assistant address and paste a token first."; }
  else {
    JsonArray list = doc["s"].to<JsonArray>();
    int nT = 0, nH = 0, nC = 0;
    int code = haFindAt(base, token, list, nT, nH, nC);
    if (code < 0 && !haHasPort(base)) {           // Home Assistant normally listens on port 8123
      String alt = base + ":8123";
      int c2 = haFindAt(alt, token, list, nT, nH, nC);
      if (c2 > 0) { code = c2; base = alt; }
    }
    doc["url"] = base; doc["code"] = code; doc["nT"] = nT; doc["nH"] = nH; doc["nC"] = nC;
    if (code != 200) doc["err"] = haCodeText(code) + (code < 0 ? " at " + base + ". Is the address right? Home Assistant usually uses port 8123, e.g. http://192.168.1.20:8123" : "");
  }
  String out; serializeJson(doc, out);
  server.send(200, "application/json", out);
}
