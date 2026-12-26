// 새해 계획 양 — Waveshare ESP32-S3-Touch-AMOLED-1.64
// 누르는 법: 고를 때는 보이는 것을 바로 누른다. 평소에는 가운데 = 했어, 양옆이나 밀기 = 다른 목표, 길게(1초) = 메뉴
// 무엇을 언제 보여 줄지는 flow.h, 그리기와 터치와 저장은 이 파일.
// 날짜는 이 프로그램을 보드에 넣은 때부터 센다. 전원이 꺼지면 마지막으로 저장한 시각부터 이어 간다(시리얼 T로 맞출 수도 있다).
// 시리얼: l 왼쪽, m 가운데, r 오른쪽, P<x>,<y> 그 자리, < > 밀기, L 길게, T<초> 지금 시각(한국 시각), N 하루 넘기기, R 모두 지우고 처음부터, B 껐다 켜기, V 거꾸로 세운 셈 치고 시험(껐다 켜면 원래대로), G 기울기 보기, C 얼굴색 바꾸기, S 화면을 맥으로, d 상태
// 화면은 기울기 센서로 늘 바로 선다. 보드의 단추는 쓰지 않는다.
#pragma GCC optimize("O3")
#include <Arduino_GFX_Library.h>
#include <Preferences.h>
#include <Wire.h>
#include <sys/time.h>
#include "words.h"
#include "flow.h"
struct Col; struct Skin;

#define PANEL_W 280
#define PANEL_H 456
static const int W = 456, H = 280;
static const float K = 1.14f, OY = 5;  // 맥북 화면(400x236) 좌표를 보드 화면(456x280)으로

Arduino_DataBus *bus = new Arduino_ESP32QSPI(46, 10, 11, 12, 13, 14);
Arduino_CO5300 *panel = new Arduino_CO5300(bus, 21, 0, PANEL_W, PANEL_H, 20, 0, 20, 0);
Arduino_Canvas *cv = new Arduino_Canvas(PANEL_W, PANEL_H, panel);
Preferences prefs;
uint16_t *fb;
int flip = 0;

// ---- 터치 (FT3168, 기울기 센서와 같은 선) ----
QueueHandle_t presses;
volatile int touchId = -1, touches = 0, rawX = -1, rawY = -1, lastPress = 0;
static bool ftRead(uint8_t reg, uint8_t *v, int n) {
  Wire.beginTransmission(0x38); Wire.write(reg);
  if (Wire.endTransmission(false) != 0 || (int)Wire.requestFrom(0x38, n) != n) return false;
  for (int i = 0; i < n; i++) v[i] = Wire.read();
  return true;
}
static void ftWrite(uint8_t reg, uint8_t v) { Wire.beginTransmission(0x38); Wire.write(reg); Wire.write(v); Wire.endTransmission(); }
static void press(int k, int x = 0, int y = 0) { lastPress = k; int e = k | x << 4 | y << 16; xQueueSend(presses, &e, 0); }
// ---- 화면 바로 세우기: 보드의 기울기 센서(QMI8658) ----
static volatile float grav[3] = {0, 0, 0}; static volatile int turn = -1; static volatile bool imuOk = false;  // turn: 화면이 있어야 할 방향
static const int DOWN_AXIS = 1; static volatile float downSign = -1;  // 양이 똑바로 서 있을 때 아래를 보는 축과 방향
static void wireStart() {  // 다시 켜질 때 센서가 말하던 중이었으면 선을 붙잡고 있으므로 먼저 풀어 준다
  pinMode(47, INPUT_PULLUP); pinMode(48, OUTPUT_OPEN_DRAIN);
  for (int i = 0; i < 18; i++) { digitalWrite(48, i & 1); delayMicroseconds(10); }
  pinMode(47, OUTPUT_OPEN_DRAIN); digitalWrite(47, LOW); delayMicroseconds(10); digitalWrite(48, HIGH); delayMicroseconds(10); digitalWrite(47, HIGH); delayMicroseconds(10);
  Wire.begin(47, 48, 400000); Wire.setTimeOut(20);
}
static bool imuW(uint8_t reg, uint8_t v) { Wire.beginTransmission(0x6B); Wire.write(reg); Wire.write(v); return Wire.endTransmission() == 0; }
static bool imuR(uint8_t reg, uint8_t *v, int n) {
  Wire.beginTransmission(0x6B); Wire.write(reg);
  if (Wire.endTransmission(false) != 0 || (int)Wire.requestFrom(0x6B, n) != n) return false;
  for (int i = 0; i < n; i++) v[i] = Wire.read();
  return true;
}
static void upright(uint32_t t) {  // 0.25초마다 한 번 재고, 1초 넘게 거꾸로면 화면을 돌린다. 눕혀 두면 그대로 둔다
  static uint32_t at = 0; static int hold = 0, bad = 0; if (t - at < 250) return; at = t;
  uint8_t v[6], id = 0;
  if (!imuOk) { if (bad && bad++ < 20) return; bad = 1; imuW(0x60, 0xB0); vTaskDelay(pdMS_TO_TICKS(30)); imuOk = imuR(0x00, &id, 1) && id == 0x05 && imuW(0x08, 0) && imuW(0x02, 0x40) && imuW(0x03, 0x13) && imuW(0x06, 0) && imuW(0x08, 1); return; }  // 처음부터 다시 켜기, ±4g
  if (!imuR(0x35, v, 6)) { imuOk = false; return; }
  for (int i = 0; i < 3; i++) grav[i] = grav[i] + ((int16_t)(v[i * 2] | v[i * 2 + 1] << 8) / 8192.0f - grav[i]) * .5f;
  float d = grav[DOWN_AXIS] * downSign; int w = d > .5f ? 0 : d < -.5f ? 1 : flip;
  if (w == flip) hold = 0; else if (++hold >= 4) { turn = w; hold = 0; }
}
static void touchTask(void *) {
  wireStart();
  ftWrite(0x00, 0); ftWrite(0xA5, 0);
  uint8_t id; if (ftRead(0xA3, &id, 1)) touchId = id;
  bool down = false, held = false; uint32_t downAt = 0, upAt = 0, repAt = 0; int x = 0, y = 0, x0 = 0, lost = 0;
  for (;;) {
    uint8_t v[5]; uint32_t t = millis();
    if (ftRead(0x02, v, 5)) {
      int n = v[0] & 15; bool d = n > 0 && n <= 5;
      if (d && (down || t - upAt > 100)) {
        lost = 0; rawX = ((v[1] & 15) << 8) | v[2]; rawY = ((v[3] & 15) << 8) | v[4];
        x = flip ? W - 1 - rawY : rawY; y = flip ? rawX : H - 1 - rawX;  // 세로로 만든 판을 눕혀 쓴다
        if (!down) { x0 = x; down = true; held = false; downAt = t; touches++; }
        else if (abs(x - x0) > 70) {}  // 밀고 있는 중
        else if (numeric(mode) && (x < 132 || x > 324)) {  // 숫자는 누르고 있으면 계속 바뀐다
          if (t - downAt > 450 && t - repAt > 90) { held = true; repAt = t; press(MID, x, y); }
        } else if (!held && t - downAt > 900) { held = true; press(LONG); }
      } else if (!d && down && ++lost >= 2) {
        down = false; upAt = t; if (held) {} else if (abs(x - x0) > 70) press(x < x0 ? NEXT : PREV); else press(MID, x, y);
      }
    }
    if (!down) upright(t);
    vTaskDelay(pdMS_TO_TICKS(12));
  }
}

// ---- 그리기 ----
// 얼굴색. 0 검정(처음 고른 그림 그대로, 쓰는 것), 1 살구색 바탕(화면 테두리가 보여서 안 씀), 2 살구색에 까만 눈
struct Col { float r, g, b; };
struct Skin { Col bg, ink, pink, line, cheek, nose; float cheekA; };
static Skin SKINS[] = {
  {{0, 0, 0}, {255, 255, 255}, {255, 154, 168}, {120, 72, 80}, {187, 120, 124}, {205, 137, 145}, .92f},  // 볼, 코: 이 화면은 빨강이 진하게 보여서 그림 색보다 덜 빨갛게 적는다
  {{251, 233, 186}, {52, 32, 28}, {206, 74, 92}, {222, 186, 140}, {188, 88, 92}, {230, 126, 138}, .92f},
  {{251, 233, 186}, {52, 32, 28}, {206, 74, 92}, {222, 186, 140}, {240, 160, 140}, {224, 104, 120}, .8f}};
int skin = 0; bool fullPush = true; uint16_t *bgBuf;
static const Skin &K0() { return SKINS[skin]; }
static void makeBg() {  // 화면을 끝까지 채운다. 둥근 모양은 머리 구멍이 만든다
  const Col c = K0().bg; uint16_t q = (((int)c.r & 0xF8) << 8) | (((int)c.g & 0xFC) << 3) | ((int)c.b >> 3);
  for (int i = 0; i < PANEL_W * PANEL_H; i++) bgBuf[i] = q;
  fullPush = true;
}
static inline float cl(float v, float a = 0, float b = 1) { return v < a ? a : v > b ? b : v; }
static inline void px(int x, int y, float r, float g, float b, float a) {
  if (a <= 0.004f || x < 0 || y < 0 || x >= W || y >= H) return;
  uint16_t *p = flip ? fb + (PANEL_H - 1 - x) * PANEL_W + y : fb + x * PANEL_W + (PANEL_W - 1 - y);
  if (a > .994f) { *p = (((int)r & 0xF8) << 8) | (((int)g & 0xFC) << 3) | ((int)b >> 3); return; }
  uint16_t c = *p; float q = 1 - a;
  int R = r * a + ((c >> 11) << 3) * q, G = g * a + (((c >> 5) & 63) << 2) * q, B = b * a + ((c & 31) << 3) * q;
  *p = ((R & 0xF8) << 8) | ((G & 0xFC) << 3) | (B >> 3);
}
static void ell(float cx, float cy, float rx, float ry, float r, float g, float b, float a) {
  float m = fmaxf(1, fminf(rx, ry)), edge = (1 + .6f / m) * (1 + .6f / m), core = (1 - .6f / m) * (1 - .6f / m), ix = 1 / rx, iy = 1 / ry;
  for (int y = cy - ry - 1; y <= cy + ry + 1; y++) for (int x = cx - rx - 1; x <= cx + rx + 1; x++) {
    float u = (x - cx) * ix, v = (y - cy) * iy, d2 = u * u + v * v;
    if (d2 > edge) continue;
    if (d2 < core) { px(x, y, r, g, b, a); continue; }
    px(x, y, r, g, b, a * cl(0.5f - (sqrtf(d2) - 1) * m));
  }
}
static void cheek(float cx, float cy, float a) {
  const float rx = 38 * K, ry = 29.3f * K;
  for (int y = cy - ry; y <= cy + ry; y++) for (int x = cx - rx; x <= cx + rx; x++) {
    float u = (x - cx) / rx, v = (y - cy) / ry, d = sqrtf(u * u + v * v);
    if (d < 1) px(x, y, K0().cheek.r, K0().cheek.g, K0().cheek.b, a * (d < .72f ? 1 - .11f * d : .92f * (1 - d) / .28f));
  }
}
static void smileEye(float cx, float cy, float a) {  // 웃는 눈
  cy += 20 * K; const float R = 36 * K, w = 5.5f * K, s = sinf(.37f * PI) * R, c = -cosf(.37f * PI) * R;
  for (int y = cy - R - w - 1; y <= cy + w; y++) for (int x = cx - R - w - 1; x <= cx + R + w + 1; x++) {
    float u = x - cx, v = y - cy, d = (v < 0 && fabsf(u) * -c <= -v * s) ? fabsf(sqrtf(u * u + v * v) - R) : hypotf(fabsf(u) - s, v - c);
    if (skin) px(x, y, K0().ink.r, K0().ink.g, K0().ink.b, a * cl(0.5f + w - d)); else px(x, y, 228, 237, 245, a * cl(0.5f + w - d));
  }
}
static void img4(const uint8_t *a4, int w, int h, int x0, int y0, float r, float g, float b, float a) {
  int st = (w + 1) / 2;
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { uint8_t q = a4[y * st + x / 2], v = x & 1 ? q & 15 : q >> 4; if (v) px(x0 + x, y0 + y, r, g, b, a * v / 15.0f); }
}
static uint32_t nextChar(const char *&s) {
  uint8_t c = *s++; if (c < 0x80) return c;
  uint32_t v = c < 0xE0 ? c & 31 : c & 15; for (int n = c < 0xE0 ? 1 : 2; n--;) v = v << 6 | (*s++ & 63);
  return v;
}
int missing = 0;
static const Glyph *glyph(const Font &f, uint32_t c) {
  int a = 0, b = f.n - 1; while (a <= b) { int m = (a + b) / 2; if (f.g[m].c == c) return &f.g[m]; if (f.g[m].c < c) a = m + 1; else b = m - 1; }
  missing++; return nullptr;
}
static int textW(const Font &f, const char *s) { int w = 0; while (*s) { const Glyph *q = glyph(f, nextChar(s)); if (q) w += q->adv; } return w / 16; }
static void text(const Font &f, const char *s, int cy, float r, float g, float b, float a, int cx = W / 2) {
  int x = (cx * 2 - textW(f, s)) * 8, base = cy + f.size * 36 / 100;
  while (*s) { const Glyph *q = glyph(f, nextChar(s)); if (!q) continue; if (q->w) img4(q->a, q->w, q->h, x / 16 + q->dx, base + q->dy, r, g, b, a); x += q->adv; }
}
static void bar(float x1, float y1, float x2, float y2, float w, float r, float g, float b, float a) {  // 끝이 둥근 굵은 선
  float dx = x2 - x1, dy = y2 - y1, L = dx * dx + dy * dy;
  for (int y = fminf(y1, y2) - w - 1; y <= fmaxf(y1, y2) + w + 1; y++) for (int x = fminf(x1, x2) - w - 1; x <= fmaxf(x1, x2) + w + 1; x++) {
    float t = cl(((x - x1) * dx + (y - y1) * dy) / L); px(x, y, r, g, b, a * cl(.5f + w - hypotf(x - x1 - t * dx, y - y1 - t * dy)));
  }
}
float lookX = 0, lookY = 0, blinkK = 1, smile = 0, faceK = 1;  // 표정은 눈으로만
static void drawFace(float a, uint32_t t) {
  float bob = sinf(t / 900.0f) * 1.8f + OY, ey = 121 * K + bob;
  cheek(73 * K, 176 * K + bob, K0().cheekA * a); cheek(327 * K, 176 * K + bob, K0().cheekA * a);
  for (int i = 0; i < 2; i++) {
    float ex = (i ? 297 : 103) * K;
    if (smile > .5f) { smileEye(ex, ey, a); continue; }
    if (skin == 2) {  // 까만 눈
      float X = ex + lookX * 6, Y = ey + lookY * 5 * blinkK; ell(X, Y, 39 * K, fmaxf(3, 40 * K * blinkK), 38, 22, 20, a);
      if (blinkK > .12f) { ell(X + 15, Y - 17 * blinkK, 12.5f, 12.5f * blinkK, 255, 255, 255, a); ell(X - 13, Y + 16 * blinkK, 5.5f, 5.5f * blinkK, 255, 255, 255, .9f * a); }
      continue;
    }
    float X = ex + lookX * 9, Y = ey + lookY * 7 * blinkK;
    ell(ex, ey, 47 * K, fmaxf(2.5f, 45.5f * K * blinkK), 228, 237, 245, a);
    if (blinkK > .12f) { ell(X, Y, 33.5f * K, 35.5f * K * blinkK, 4, 4, 4, a); ell(X + 17, Y - 17 * blinkK, 9.6f, 9.6f * blinkK, 241, 242, 243, a); }
  }
  img4(NOSE_a, NOSE_W, NOSE_H, 183 * K, 130 * K + bob, K0().nose.r, K0().nose.g, K0().nose.b, a); ell(210.5f * K, 135 * K + bob, 2.8f, 1.9f, 255, 255, 255, .7f * a);
}
static void drawCells(float a) {  // 여러 개를 펼쳐 놓고 바로 누르는 화면
  const float lr = K0().line.r, lg = K0().line.g, lb = K0().line.b; const Col pk = K0().pink, ik = K0().ink;
  if (scr.lay == 3) {
    text(F40, scr.top, 66, K0().pink.r, K0().pink.g, K0().pink.b, a); bar(228, 118, 228, 226, 1.2f, lr, lg, lb, a);
    for (int i = 0; i < 2; i++) text(F44, scr.cell[i], 170, K0().ink.r, K0().ink.g, K0().ink.b, a, i ? 338 : 118);
    return;
  }
  bar(56, 140, 400, 140, 1.2f, lr, lg, lb, a);
  if (scr.lay == 1) {
    bar(228, 52, 228, 232, 1.2f, lr, lg, lb, a);
    for (int i = 0; i < 4; i++) {
      int cx = i & 1 ? 336 : 120, cy = i < 2 ? 76 : 178; bool on = scr.mark >> i & 1;
      text(F44, scr.cell[i], cy, K0().ink.r, K0().ink.g, K0().ink.b, a, cx); text(F28, scr.sub[i], cy + 38, on ? pk.r : skin ? ik.r : 255, on ? pk.g : skin ? ik.g : 190, on ? pk.b : skin ? ik.b : 198, a * (on ? 1 : .7f), cx + (i & 1 ? 10 : -10));
    }
    if (scr.cell[4][0]) { ell(228, 140, 50, 50, K0().bg.r, K0().bg.g, K0().bg.b, a); ell(228, 140, 44, 44, K0().pink.r, K0().pink.g, K0().pink.b, a); text(F34, scr.cell[4], 140, skin ? 255 : 30, skin ? 250 : 12, skin ? 240 : 16, a); }
    return;
  }
  bar(160, 56, 160, 226, 1.2f, lr, lg, lb, a); bar(296, 56, 296, 226, 1.2f, lr, lg, lb, a);
  for (int i = 0; i < 6; i++) {
    int cx = i % 3 == 0 ? 92 : i % 3 == 1 ? 228 : 364, cy = i < 3 ? 96 : 186; bool on = scr.mark >> i & 1, tool = i == 5;
    text(F34, scr.cell[i], cy + (on ? 10 : 0), on || tool ? pk.r : ik.r, on || tool ? pk.g : ik.g, on || tool ? pk.b : ik.b, a, cx);
    if (on) { bar(cx - 12, cy - 24, cx - 3, cy - 15, 2.6f, K0().pink.r, K0().pink.g, K0().pink.b, a); bar(cx - 3, cy - 15, cx + 13, cy - 33, 2.6f, K0().pink.r, K0().pink.g, K0().pink.b, a); }  // 고른 표시
  }
}
static void drawWords(float a) {
  if (scr.lay) { drawCells(a); return; }
  if (scr.top[0]) text(F40, scr.top, 62, K0().pink.r, K0().pink.g, K0().pink.b, a);
  if (scr.bot[0]) text(F40, scr.bot, 226, K0().pink.r, K0().pink.g, K0().pink.b, a * .8f);
  const Font *f[] = {&F104, &F76, &F56, &F40}; int i = 0, room = scr.side ? 290 : 380;
  while (i < 3 && textW(*f[i], scr.big) > room) i++;
  text(*f[i], scr.big, 144, K0().ink.r, K0().ink.g, K0().ink.b, a);
  for (int s = 0; s < 2 && scr.side; s++) {
    bool hit = sideHit == (s ? RIGHT : LEFT) && millis() - sideAt < 200; const Col q = hit ? K0().ink : K0().pink; float cx = s ? W - 48 : 48, d = s ? 9 : -9, cy = 144;
    if (scr.side == 1) { bar(cx + d, cy, cx - d, cy - 19, 4, q.r, q.g, q.b, a); bar(cx + d, cy, cx - d, cy + 19, 4, q.r, q.g, q.b, a); }
    else { bar(cx - 14, cy, cx + 14, cy, 4, q.r, q.g, q.b, a); if (s) bar(cx, cy - 14, cx, cy + 14, 4, q.r, q.g, q.b, a); }
  }
}
// 그림이 있는 부분만 화면으로 보낸다 (가로 28~428, 세로 40~250). 처음 한 번은 전체
static void push() {
  if (fullPush) { fullPush = false; cv->flush(); return; }
  const int y0 = 40, h = 210, x0 = 28, w = 400, cx = flip ? y0 : PANEL_W - y0 - h;
  panel->startWrite(); panel->writeAddrWindow(cx, x0, h, w);
  for (int i = 0; i < w; i++) bus->writePixels(fb + (x0 + i) * PANEL_W + cx, h);
  panel->endWrite();
}

// ---- 날짜와 저장 ----
uint32_t frames = 0, fpsAt = 0, drawUs = 0, flushUs = 0; float fps = 0; bool synced = false;
static void setClock(uint32_t s) { timeval v = {(time_t)s, 0}; settimeofday(&v, nullptr); }
static uint32_t builtAt() {  // 이 프로그램을 만든(보드에 넣은) 때
  static const char MO[] = "JanFebMarAprMayJunJulAugSepOctNovDec"; char m[4] = ""; tm b = {}; int y = 0;
  sscanf(__DATE__, "%3s %d %d", m, &b.tm_mday, &y); sscanf(__TIME__, "%d:%d:%d", &b.tm_hour, &b.tm_min, &b.tm_sec);
  const char *q = strstr(MO, m); b.tm_mon = q ? (q - MO) / 3 : 0; b.tm_year = y - 1900; return mktime(&b);
}
static int dayNow() { return time(nullptr) / 86400; }
static void store() { prefs.putBytes("save3", &S0, sizeof S0); prefs.putUInt("clock", (uint32_t)time(nullptr)); }
static void load() {
  if (prefs.getBytes("save3", &S0, sizeof S0) == sizeof S0 && S0.ver == 3 && S0.n >= 0 && S0.n <= MAXG) return;
  S0 = {}; S0.ver = 3; S0.seen = dayNow();
  int32_t o[14];  // 목표를 하나만 담던 때의 기록을 옮긴다
  if (prefs.getBytes("save2", o, sizeof o) == sizeof o && o[0] == 2 && o[1] >= 0 && o[1] < NG && !o[10]) { S0.n = 1; S0.seen = o[9]; S0.it[0] = {o[1], o[2], o[3], o[4], o[5], o[6], o[7], o[8], o[11], o[12], o[13]}; }
  store();
}
static void setFlip(int f) { flip = f; prefs.putInt("flip", flip); makeBg(); }
static void setSkin(int k) { skin = (k + 3) % 3; prefs.putInt("skin", skin); panel->setBrightness(skin ? 170 : 210); makeBg(); }  // 밝은 바탕은 눈부시지 않게 조금 어둡게
static void shot() {
  const uint8_t *q = (const uint8_t *)fb; size_t left = PANEL_W * PANEL_H * 2; Serial.printf("\n@SHOT %d %u\n", flip, (unsigned)left);
  for (uint32_t s = millis(); left && millis() - s < 4000;) { size_t n = Serial.write(q, left > 512 ? 512 : left); q += n; left -= n; if (!n) delay(1); }
}
void setup() {
  Serial.begin(115200); Serial.setTxTimeoutMs(50);
  if (!cv->begin()) Serial.println("screen failed");
  fb = cv->getFramebuffer(); bgBuf = (uint16_t *)ps_malloc(PANEL_W * PANEL_H * 2);
  prefs.begin("sheep", false); flip = prefs.getInt("flip", 0); setSkin(prefs.getInt("skin", 0));
  uint32_t ck = prefs.getUInt("clock", 0), bt = builtAt(); setClock(ck > bt ? ck : bt);
  load();
  presses = xQueueCreate(8, sizeof(int));
  xTaskCreatePinnedToCore(touchTask, "touch", 4096, nullptr, 2, nullptr, 0);
  go(WAKE);
}
void loop() {
  static uint32_t last = 0;
  uint32_t t = millis(); float dt = cl((t - last) / 1000.0f, 0, .05f); last = t;
  int k; while (xQueueReceive(presses, &k, 0)) { int e = k & 15; if (e == LONG) onLong(); else if (e == NEXT || e == PREV) onSwipe(e == NEXT ? 1 : -1); else onTap(k >> 4 & 0xFFF, k >> 16); }
  if (turn >= 0) { int w = turn; turn = -1; if (w != flip) setFlip(w); }
  while (Serial.available()) { char c = Serial.read();
    if (c == 'l') onTap(48, 140); if (c == 'm') onTap(228, 140); if (c == 'r') onTap(408, 140); if (c == 'L') onLong(); if (c == '>') onSwipe(1); if (c == '<') onSwipe(-1);
    if (c == 'P') { Serial.setTimeout(60); int x = Serial.parseInt(), y = Serial.parseInt(); onTap(x, y); }
    if (c == 'K') { Serial.setTimeout(60); float v[6]; for (float &q : v) q = Serial.parseInt(); SKINS[skin].cheek = {v[0], v[1], v[2]}; SKINS[skin].nose = {v[3], v[4], v[5]}; }  // 볼 색, 코 색 바로 바꿔 보기(껐다 켜면 원래대로)
    if (c == 'V') downSign = -downSign; if (c == 'G') Serial.printf("grav=%.2f,%.2f,%.2f imu=%d flip=%d built=%u clock=%u\n", grav[0], grav[1], grav[2], imuOk, flip, (unsigned)builtAt(), (unsigned)time(nullptr)); if (c == 'C') setSkin(skin + 1); if (c == 'S') shot(); if (c == 'B') ESP.restart();
    if (c == 'R') { S0 = {}; S0.ver = 3; S0.seen = dayNow(); cur = 0; sum = false; undoDay = -1; store(); go(WAKE); }
    if (c == 'N' && S0.n) { S0.skip++; jump = true; }
    if (c == 'T') { Serial.setTimeout(60); uint32_t v = Serial.parseInt(); if (v > 1700000000) { setClock(v); synced = true; prefs.putUInt("clock", v); } }
    if (c == 'd') {
      Serial.printf("mode=%s lay=%d top=[%s] big=[%s] bot=[%s] cells=[%s,%s,%s,%s,%s,%s] mark=%d n=%d cur=%d sum=%d needs=%d today=%d skip=%d synced=%d clock=%u touch_id=0x%02X touches=%d raw=%d,%d press=%d missing=%d fps=%.1f draw=%u flush=%u flip=%d skin=%d\n",
        MN[mode], scr.lay, scr.top, scr.big, scr.bot, scr.cell[0], scr.cell[1], scr.cell[2], scr.cell[3], scr.cell[4], scr.cell[5], scr.mark, (int)S0.n, cur, sum, needs(), today(), (int)S0.skip, synced, (unsigned)time(nullptr), touchId, touches, rawX, rawY, lastPress, missing, fps, drawUs, flushUs, flip, skin);
      for (int i = 0; i < S0.n; i++) { const Item &v = S0.it[i]; Serial.printf(" %s/%d done=%d last=%d slips=%d val=%d", GG(v).noun, (int)v.amount, (int)v.done, (int)v.last, (int)v.slips, (int)v.val); }
      Serial.println();
    } }
  static uint32_t clockAt = 0; if (t - clockAt > 900000) { clockAt = t; prefs.putUInt("clock", (uint32_t)time(nullptr)); }  // 15분마다 시각을 적어 둔다
  tick();
  t = millis(); uint32_t u = t - since;
  bool words = mode != WAKE && mode != EYES && mode != HAPPY && mode != SAD;
  float want = words ? 0 : 1, e = 1 - expf(-dt * 9);
  faceK += (want - faceK) * e;
  static float gx = 0, gy = 0; static uint32_t nextLook = 0, nextBlink = 2500, blinkAt = 0;
  if (t > nextLook) { nextLook = t + 900 + esp_random() % 2200; bool mid = esp_random() % 3 == 0; gx = mid ? 0 : (int)(esp_random() % 200) / 100.0f - 1; gy = mid ? 0 : (int)(esp_random() % 120) / 100.0f - .6f; }
  lookX += (gx - lookX) * (1 - expf(-dt * 14)); lookY += (gy - lookY) * (1 - expf(-dt * 14));
  if (t > nextBlink) { blinkAt = t; nextBlink = t + 2200 + esp_random() % 3000; }
  float bk = millis() - blinkAt < 180 && blinkAt ? fabsf(1 - (t - blinkAt) / 90.0f) : 1;
  blinkK = mode == WAKE ? fminf(bk, cl((u - 700.0f) / 500)) : bk; if (mode == SAD) { blinkK *= .5f; lookX = 0; lookY = .9f; }  // 시무룩
  blinkK = cl(blinkK, .03f); smile = mode == HAPPY;
  uint32_t t0 = micros();
  memcpy(fb, bgBuf, PANEL_W * PANEL_H * 2);
  float fa = cl(faceK * 1.8f - .8f), wa = cl((1 - faceK) * 1.8f - .8f);
  if (fa > .01f) drawFace(fa, t);
  if (wa > .01f && (scr.big[0] || scr.lay)) drawWords(wa);
  uint32_t t1 = micros(); push(); drawUs = t1 - t0; flushUs = micros() - t1; frames++;
  if (t - fpsAt > 2000) { fps = frames * 1000.0f / (t - fpsAt); frames = 0; fpsAt = t; }
}
