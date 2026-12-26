// 목표를 고르고 매일 쓰는 흐름. 그리는 것과 떼어 놓아서 맥에서도 돌려볼 수 있다.
// 목표는 20개까지 담고, 평소에는 양 얼굴이 보인다. 할 일은 사이사이 잠깐 나오고, 건드리면 바로 나온다.
// 세는 방법은 네 가지뿐이다. 목표를 더 넣으려면 GOALS 맨 뒤에 한 줄만 더한다.
//   모으기: 하나 할 때마다 누른다 / 매일 하기: 하루 한 번 누른다
//   끊기: 날짜는 알아서 세고 못 참은 날만 누른다 / 줄이기: 일주일에 한 번 숫자를 넣는다
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
enum Press { LEFT = 1, MID, RIGHT, LONG, NEXT, PREV };  // NEXT, PREV 는 옆으로 밀기
enum Kind { COLLECT, DAILY, QUIT, REDUCE };
static const char *KINDS[] = {"모으기", "매일 하기", "끊기", "줄이기"};
static const char *EXAMPLES[] = {"릴스·책", "운동·영어", "금연·야식", "몸무게·커피"};
// per: 모으기는 한 번 누를 때 늘어나는 양, 줄이기는 10이면 소수 한 자리. lo2: 줄이기의 가장 낮은 목표. weeks: 줄이기 기간
struct Goal { int kind; const char *noun, *unit, *pre, *ask; int per, def, lo, hi, step, lo2, weeks; };
static const Goal GOALS[] = {
  {COLLECT, "릴스", "개", "", "몇 개?", 1, 100, 10, 300, 10, 0, 0},
  {COLLECT, "책", "권", "", "몇 권?", 1, 30, 5, 200, 5, 0, 0},
  {COLLECT, "저축", "만원", "", "얼마?", 10, 500, 100, 3000, 100, 0, 0},
  {COLLECT, "유튜브", "개", "", "몇 개?", 1, 50, 5, 300, 5, 0, 0},
  {COLLECT, "블로그", "개", "", "몇 개?", 1, 50, 10, 300, 10, 0, 0},
  {COLLECT, "등산", "번", "", "몇 번?", 1, 12, 2, 100, 2, 0, 0},
  {COLLECT, "여행", "번", "", "몇 번?", 1, 4, 1, 30, 1, 0, 0},
  {COLLECT, "영화", "편", "", "몇 편?", 1, 50, 5, 300, 5, 0, 0},
  {DAILY, "운동", "분", "", "하루 몇 분?", 1, 30, 5, 180, 5, 0, 0},
  {DAILY, "영어", "분", "", "하루 몇 분?", 1, 30, 5, 180, 5, 0, 0},
  {DAILY, "공부", "분", "", "하루 몇 분?", 1, 60, 10, 300, 10, 0, 0},
  {DAILY, "일기", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {DAILY, "약 먹기", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {DAILY, "스트레칭", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {DAILY, "명상", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {DAILY, "물 마시기", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "금연", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "금주", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "야식", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "배달", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "군것질", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "게임", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "쇼핑", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "탄산", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {REDUCE, "몸무게", "kg", "", "", 10, 700, 450, 1500, 10, 400, 52},
  {REDUCE, "허리둘레", "cm", "", "", 1, 85, 55, 130, 1, 50, 52},
  {REDUCE, "커피", "잔", "하루 ", "", 1, 4, 1, 10, 1, 0, 12},
  {REDUCE, "폰 시간", "시간", "하루 ", "", 1, 5, 1, 12, 1, 0, 12},
  {REDUCE, "담배", "개비", "하루 ", "", 1, 10, 1, 40, 1, 0, 12},
  // 저장된 기록이 순서로 목표를 찾으므로 새 목표는 항상 맨 뒤에 붙인다
  {COLLECT, "캠핑", "번", "", "몇 번?", 1, 6, 1, 50, 1, 0, 0},
  {COLLECT, "봉사", "번", "", "몇 번?", 1, 12, 1, 100, 1, 0, 0},
  {DAILY, "산책", "분", "", "하루 몇 분?", 1, 30, 5, 180, 5, 0, 0},
  {DAILY, "청소", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "늦잠", "", "", "", 1, 0, 0, 0, 0, 0, 0},
  {QUIT, "SNS", "", "", "", 1, 0, 0, 0, 0, 0, 0}};
static const int NG = sizeof GOALS / sizeof GOALS[0], YEAR = 365, MAXG = 20;

// amount: 모으기는 누를 횟수, 매일은 분, 줄이기는 목표값. val/cap: 줄이기의 지금 값과 이번 주 기준
struct Item { int32_t goal, amount, start, last, done, slips, pFrom, pDone, val, cap, first; };
struct Save { int32_t ver, n, seen, skip; Item it[MAXG]; } S0, un;  // skip: 시험으로 넘긴 날
static int cur = 0, undoDay = -1, undoCur = 0; static bool sum = false;  // sum: "오늘 끝!" 화면
static int dayNow();          // 오늘 날짜(1970년부터 며칠째)
static void store();          // S0 를 저장
static Item &sv() { return S0.it[cur]; }
static const Goal &GG(const Item &v) { return GOALS[v.goal]; }
static int today() { return dayNow() + S0.skip; }
static int imax(int a, int b) { return a > b ? a : b; }
static int imin(int a, int b) { return a < b ? a : b; }
static int toNewYear(int d) {  // 다음 1월 1일까지 며칠
  int z = d + 719468, era = z / 146097, doe = z - era * 146097, yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  int doy = doe - (365 * yoe + yoe / 4 - yoe / 100), mp = (5 * doy + 2) / 153, y = yoe + era * 400 + (mp >= 10);
  int q = y, e = q / 400, w = q - e * 400;  // y+1년 1월 1일 = (y년 기준) 306일째
  return e * 146097 + (w * 365 + w / 4 - w / 100 + 306) - 719468 - d;
}
static int due(const Item &v) {  // 모으기: 다음 하나를 끝낼 날. 남은 것을 남은 날에 고르게 나눈다
  int i = v.done - v.pDone + 1, D = YEAR - (v.pFrom - v.start), R = imax(1, v.amount - v.pDone);
  return imax(v.pFrom, v.pFrom + i * D / R - 1);
}
static int held(const Item &v) { return today() - v.start + 1 - v.slips; }  // 끊기: 참은 날
static bool ended(const Item &v) {
  if (GG(v).kind == REDUCE) return v.val <= v.amount;
  return today() - v.start >= YEAR || (GG(v).kind == COLLECT && v.done >= v.amount);
}
static bool need(const Item &v) {  // 오늘 눌러야 하는 것인가
  int t = today(), k = GG(v).kind; if (t < v.start || ended(v)) return false;
  return k == DAILY ? v.last != t : k == COLLECT ? due(v) <= t : k == REDUCE ? t >= v.last + 7 : false;
}
static int needs() { int n = 0; for (int i = 0; i < S0.n; i++) n += need(S0.it[i]); return n; }
static bool didToday() { for (int i = 0; i < S0.n; i++) { const Item &v = S0.it[i]; if (v.last == today() && GG(v).kind != QUIT && !(GG(v).kind == REDUCE && v.last == v.start)) return true; } return false; }
static void setCap(Item &v) { int w = imax(1, GG(v).weeks - (v.last - v.start) / 7), d = v.val - v.amount; v.cap = v.amount + d * (w - 1) / w; }

// lay: 0 글자 세 줄, 1 네 모서리(가운데 단추), 2 여섯 칸, 3 좌우 둘. side: 0 없음, 1 ‹ ›, 2 − +
struct Scr { char top[48], big[64], bot[48]; int side, lay; char cell[6][28], sub[4][32]; int mark; } scr = {};
enum Mode : int { WAKE, EYES, HOME, HAPPY, SAD, COUNT, ASK, KIND, GOAL, NUM, NUM2, WHEN, DROP, FULL, PLANNED, MENU, MISSED, NEXTDAY, INPUT_, SLIPASK, MODES } mode = WAKE;
static const char *MN[] = {"WAKE", "EYES", "HOME", "HAPPY", "SAD", "COUNT", "ASK", "KIND", "GOAL", "NUM", "NUM2", "WHEN", "DROP", "FULL", "PLANNED", "MENU", "MISSED", "NEXTDAY", "INPUT", "SLIPASK"};
enum Act { NONE, DO, PUT, SLIP, TELL } act = NONE;
uint32_t since = 0, sideAt = 0, touchAt = 0; int sideHit = 0;
int pickKind = 0, page = 0, pick = 0, num = 0, nowVal = 0, late = 0, gap = 1, diff = 0, told = 0; bool jump = false, lateSplit = false, party = false;  // party: 목표 하나를 방금 다 이뤘다
static bool numeric(int m) { return m == NUM || m == NUM2 || m == INPUT_; }
static int kindGoal(int k, int i) { for (int g = 0; g < NG; g++) if (GOALS[g].kind == k && i-- == 0) return g; return -1; }
static int kindSize(int k) { int n = 0; for (int i = 0; i < NG; i++) n += GOALS[i].kind == k; return n; }
static int has(int g) { for (int i = 0; i < S0.n; i++) if (S0.it[i].goal == g) return i; return -1; }
static int chosen(int k) { int n = 0; for (int i = 0; i < S0.n; i++) n += GG(S0.it[i]).kind == k; return n; }
static bool undoOk() { return undoDay == today(); }
static void amt(char *o, const Goal &g, int v, bool dec) { if (g.kind == REDUCE && g.per == 10 && dec) sprintf(o, "%d.%d%s", v / 10, v % 10, g.unit); else sprintf(o, "%d%s", g.kind == REDUCE ? v / g.per : v, g.unit); }
#define SET(d, ...) snprintf(d, sizeof d, __VA_ARGS__)
static void show(const char *top, const char *big, const char *bot, int side) { SET(scr.top, "%s", top); SET(scr.big, "%s", big); SET(scr.bot, "%s", bot); scr.side = side; scr.lay = 0; }
static void halves(const char *top, const char *a, const char *b) { SET(scr.top, "%s", top); SET(scr.cell[0], "%s", a); SET(scr.cell[1], "%s", b); scr.big[0] = scr.bot[0] = 0; scr.side = 0; scr.lay = 3; }
static void cells(const char *const *c) { for (int i = 0; i < 6; i++) SET(scr.cell[i], "%s", c[i]); scr.top[0] = scr.big[0] = scr.bot[0] = 0; scr.side = scr.mark = 0; scr.lay = 2; }

static void go(Mode m) {
  char a[48] = "", b[64] = "", c[48] = "", q[24], r[24];
  if (m == HOME && !S0.n) m = ASK;
  if (m == HOME && cur >= S0.n) cur = 0;
  if (m == HOME && !sum && GG(sv()).kind == REDUCE && need(sv())) { num = sv().val; m = INPUT_; }
  mode = m; since = millis();
  if (m == HOME && sum) { act = NONE; show("잘했어", "오늘 끝!", "내일 또 봐", 0); }
  else if (m == HOME) {
    const Item &v = sv(); const Goal &g = GG(v); int t = today(), s = S0.n > 1; act = NONE;
    if (ended(v)) {
      act = TELL;
      if (g.kind == COLLECT && v.done < v.amount) { amt(q, g, v.done * g.per, false); SET(b, "%s 했어!", q); show("1년 동안", b, "", s); }
      else if (g.kind == COLLECT) { amt(q, g, v.amount * g.per, false); SET(a, "%s %s", g.noun, q); show(a, "다 했어!", "", s); }
      else if (g.kind == REDUCE) { amt(q, g, v.amount, false); SET(a, "%s %s%s", g.noun, g.pre, q); show(a, "해냈어!", "", s); }
      else { SET(a, "%s 1년", g.noun); show(a, "해냈어!", "", s); }
    } else if (t < v.start) { SET(b, "%d일 뒤 시작", (int)v.start - t); show(g.noun, b, "1월 1일부터", s); }
    else if (g.kind == COLLECT) {
      int n = due(v) - t + 1; act = DO; amt(q, g, g.per, false); SET(b, "%s %s", g.noun, q);
      if (n <= 1) SET(a, "오늘까지"); else SET(a, "%d일 안에", n);
      show(a, b, "다 하면 눌러", s);
    } else if (g.kind == DAILY && v.last == t) { act = TELL; SET(a, "%d일째!", (int)v.done); SET(b, "%s 끝!", g.noun); show(a, b, "내일 또 봐", s); }
    else if (g.kind == DAILY) {
      act = DO; if (v.amount) SET(b, "%s %d%s", g.noun, (int)v.amount, g.unit); else SET(b, "%s", g.noun);
      if (needs() > 1) SET(a, "오늘 할 일 %d개", needs()); else SET(a, "오늘 할 일");
      show(a, b, "다 하면 눌러", s);
    } else if (g.kind == QUIT && v.last == t) { act = TELL; if (held(v) > 0) { SET(b, "%d일 참았어", held(v)); show("괜찮아", b, "내일 또 하자", s); } else show("괜찮아", "내일 또 하자", "", s); }
    else if (g.kind == QUIT) { act = SLIP; SET(b, "%d일째", held(v)); show(g.noun, b, "못 참았으면 눌러", s); }
    else { act = PUT; amt(q, g, v.cap, true); SET(b, "%s%s까지", g.pre, q); SET(c, "%d일 뒤에 물어볼게", (int)v.last + 7 - t); show("이번 주는", b, c, s); }
  }
  if (m == ASK) show("올해 뭐 할래?", "나한테 맡겨", "누르면 골라", 0);
  if (m == KIND) {
    static const char *N[6] = {"", "", "", "", "", ""}; cells(N); scr.lay = 1;
    for (int i = 0; i < 4; i++) { int n = chosen(i); SET(scr.cell[i], "%s", KINDS[i]); if (n) { SET(scr.sub[i], "%d개 골랐어", n); scr.mark |= 1 << i; } else SET(scr.sub[i], "%s", EXAMPLES[i]); }
    if (S0.n) SET(scr.cell[4], "시작");
  }
  if (m == GOAL) {
    const char *N[6]; int mk = 0; for (int i = 0; i < 5; i++) { int g = kindGoal(pickKind, page * 5 + i); N[i] = g < 0 ? "" : GOALS[g].noun; if (g >= 0 && has(g) >= 0) mk |= 1 << i; }
    N[5] = (page + 1) * 5 < kindSize(pickKind) ? "더 보기" : "뒤로"; cells(N); scr.mark = mk;
  }
  if (m == NUM || m == NUM2) { const Goal &g = GOALS[pick]; amt(q, g, num, false); SET(b, "%s%s", g.pre, q); if (m == NUM2) SET(a, "목표는?"); else if (g.kind == REDUCE) SET(a, "지금은?"); else SET(a, "%s %s", g.noun, g.ask); show(a, b, "가운데 눌러", 2); }
  if (m == INPUT_) { const Goal &g = GG(sv()); amt(q, g, num, true); SET(a, "이번 주 %s?", g.noun); SET(b, "%s%s", g.pre, q); show(a, b, "가운데 눌러", 2); }
  if (m == WHEN) { SET(a, "%s 언제부터?", GOALS[pick].noun); halves(a, "오늘", "1월 1일"); }
  if (m == DROP) { SET(a, "%s 뺄까?", GOALS[pick].noun); halves(a, "그냥 둬", "빼줘"); }
  if (m == SLIPASK) { SET(a, "%s 어땠어?", GG(sv()).noun); halves(a, "참았어", "못 참았어"); }
  if (m == FULL) show("20개까지야", "꽉 찼어", "", 0);
  if (m == PLANNED) { SET(a, "%d개 맡았어", (int)S0.n); show(a, "하나씩 알려줄게", "", 0); }
  if (m == COUNT) {
    const Item &v = sv(); const Goal &g = GG(v); SET(a, "%s 지금까지", g.noun);
    if (g.kind == COLLECT) {
      amt(q, g, v.done * g.per, false); amt(r, g, (told ? v.amount - v.done : v.amount) * g.per, false);
      if (told) { SET(a, "%s %s 했어!", g.noun, q); SET(b, "%s 남았어", r); } else SET(b, "%s 중 %s", r, q);
    } else if (g.kind == DAILY) { if (told) { SET(a, "%s %d일째!", g.noun, (int)v.done); SET(b, "오늘 %d개 더", needs()); } else SET(b, "%d일 했어", (int)v.done); }
    else if (g.kind == QUIT) SET(b, "%d일 참았어", v.start > today() ? 0 : imax(0, held(v)));
    else {
      int d = told ? diff : v.first - v.val; amt(q, g, d < 0 ? -d : d, true); amt(r, g, v.val - v.amount, true);
      if (told) { if (d) SET(a, "%s %s", q, d > 0 ? "줄었어!" : "늘었어"); else SET(a, "그대로야"); if (d > 0) SET(b, "%s 남았어", r); else SET(b, "괜찮아"); }
      else if (d > 0) SET(b, "%s 줄였어", q); else SET(b, "%s 남았어", r);
    }
    show(a, b, "", 0);
  }
  if (m == MENU) { const char *N[6] = {"목표", "기록", undoOk() ? "되돌리기" : "", "하루 뒤", "5일 뒤", "닫기"}; cells(N); }
  if (m == MISSED) { SET(a, "%d일 %s", late, lateSplit ? "밀렸네" : "쉬었네"); show(a, lateSplit ? "다시 나눴어" : "오늘 또 하자", "", 0); }
  if (m == NEXTDAY) { if (gap > 1) SET(b, "%d일 뒤 아침", gap); else SET(b, "다음 날 아침"); show("", b, "", 0); }
}
// 무엇을 보여 줄지 양이 고른다. 할 일이 남았으면 그것만, 없으면 "오늘 끝!"과 지켜보는 목표를 번갈아
static bool watch(int i) { const Item &v = S0.it[i]; return !(GG(v).kind == DAILY && v.last == today() && !ended(v)); }
static void home(bool next) {
  int n = S0.n; if (!n) { go(HOME); return; }
  if (cur >= n) cur = 0;
  if (needs()) { sum = false; for (int i = next ? 1 : 0; i <= n; i++) if (need(S0.it[(cur + i) % n])) { cur = (cur + i) % n; break; } }
  else {
    bool d = didToday(); int p = sum ? -1 : cur;
    if (!next) { sum = d; if (!d) for (int i = 0; i < n; i++) if (watch((cur + i) % n)) { cur = (cur + i) % n; break; } }
    else { sum = false; int i = p + 1; while (i < n && !watch(i)) i++; if (i < n) cur = i; else if (d) sum = true; else { i = 0; while (i < n - 1 && !watch(i)) i++; cur = i; } }
  }
  go(HOME);
}
static void flipCard(int d) { if (sum) { sum = false; cur = d > 0 ? 0 : S0.n - 1; } else cur = (cur + d + S0.n) % S0.n; go(HOME); }
static void remember() { un = S0; undoDay = today(); undoCur = cur; }
static void add(int amount, int start) {
  remember(); Item v = {}; int t = today(); v.goal = pick; v.amount = amount; v.start = v.pFrom = start;
  if (!S0.n) S0.seen = t;
  if (GOALS[pick].kind == REDUCE) { v.first = v.val = nowVal; v.last = t; setCap(v); }
  cur = S0.n; S0.it[S0.n++] = v; store(); go(KIND);
}
static void drop(int i) {
  remember(); for (int j = i; j < S0.n - 1; j++) S0.it[j] = S0.it[j + 1];
  S0.n--; cur = 0; if (!S0.n) { S0.skip = 0; S0.seen = dayNow(); undoDay = -1; }
  store(); go(S0.n ? KIND : ASK);
}
static void numMove(int d) {
  const Goal &g = mode == INPUT_ ? GG(sv()) : GOALS[pick]; int lo = g.lo, hi = g.hi, st = mode == INPUT_ ? 1 : g.step;
  if (mode == INPUT_) lo = g.lo2;
  if (mode == NUM2) { hi = nowVal - st; lo = g.per == 10 ? imax(g.lo2, nowVal - 260) : g.lo2; }  // 몸무게는 일주일에 0.5kg 넘게 빼는 목표를 못 잡게
  num = imin(hi, imax(lo, num + d * st)); go(mode);
}
static void numOk() {
  if (mode == INPUT_) { Item &v = sv(); remember(); diff = v.val - num; v.val = num; v.last = today(); setCap(v); store(); told = 1; go(diff > 0 || ended(v) ? HAPPY : COUNT); return; }
  const Goal &g = GOALS[pick];
  if (mode == NUM && g.kind == REDUCE) { nowVal = num; num = imax(g.per == 10 ? num - 50 : g.weeks > 12 ? num - 5 : num / 2, g.lo2); go(NUM2); }
  else add(g.kind == COLLECT ? num / g.per : num, today());
}
static void onLong() {  // 고르는 중이면 한 칸 뒤로, 아니면 메뉴
  touchAt = millis();
  if (mode == KIND) { if (S0.n) home(false); }
  else if (mode == GOAL) go(KIND);
  else if (mode == NUM || mode == WHEN || mode == DROP || mode == FULL) go(GOAL);
  else if (mode == NUM2) { num = nowVal; go(NUM); }
  else if (mode == MENU || mode == SLIPASK) go(HOME);
  else if (S0.n && mode != ASK && mode != WAKE) go(MENU);
}
static void onTap(int x, int y) {
  int z = x < 132 ? LEFT : x > 324 ? RIGHT : MID; uint32_t u = millis() - since; touchAt = millis();
  if (z != MID) { sideHit = z; sideAt = millis(); }
  switch (mode) {
    case ASK: go(KIND); break;
    case KIND:
      if (S0.n && (x - 228) * (x - 228) + (y - 140) * (y - 140) < 56 * 56) { cur = 0; sum = false; go(PLANNED); break; }
      pickKind = (y < 140 ? 0 : 2) + (x < 228 ? 0 : 1); page = 0; go(GOAL); break;
    case GOAL: {
      int c = (y < 140 ? 0 : 3) + (x < 160 ? 0 : x < 296 ? 1 : 2);
      if (c == 5) { if ((page + 1) * 5 < kindSize(pickKind)) { page++; go(GOAL); } else go(KIND); break; }
      int g = kindGoal(pickKind, page * 5 + c); if (g < 0) break;
      pick = g;
      if (has(g) >= 0) go(DROP); else if (S0.n >= MAXG) go(FULL);
      else if (GOALS[g].def) { num = GOALS[g].def; go(NUM); } else if (pickKind == QUIT) go(WHEN); else add(0, today());
      break; }
    case NUM: case NUM2: case INPUT_: if (z == MID) numOk(); else numMove(z == RIGHT ? 1 : -1); break;
    case WHEN: add(0, x < 228 ? today() : today() + toNewYear(today())); break;
    case DROP: if (x < 228) go(GOAL); else drop(has(pick)); break;
    case FULL: go(GOAL); break;
    case SLIPASK:
      if (u < 300) break;
      if (x < 228) { told = 2; go(HAPPY); } else { Item &v = sv(); remember(); v.last = today(); v.slips++; store(); go(SAD); }
      break;
    case MENU: {
      int c = (y < 140 ? 0 : 3) + (x < 160 ? 0 : x < 296 ? 1 : 2);
      if (c == 0) go(KIND); else if (c == 1) { told = 0; go(COUNT); }
      else if (c == 2) { if (undoOk()) { un.seen = S0.seen; un.skip = S0.skip; S0 = un; cur = imin(undoCur, imax(0, S0.n - 1)); undoDay = -1; sum = false; store(); go(HOME); } }
      else if (c == 5) go(HOME); else { S0.skip += c == 3 ? 1 : 5; jump = true; go(HOME); }
      break; }
    case HOME:
      if (u < 400) break;
      if (party) { party = false; home(false); break; }
      if (S0.n > 1 && z != MID) { flipCard(z == RIGHT ? 1 : -1); break; }
      if (act == DO) { Item &v = sv(); remember(); v.last = today(); v.done++; told = 1; store(); go(HAPPY); }
      else if (act == PUT) { num = sv().val; go(INPUT_); } else if (act == SLIP) go(SLIPASK); else if (act == TELL) { told = 0; go(COUNT); }
      break;
    case HAPPY: case SAD: case NEXTDAY: case WAKE: break;
    case EYES: if (S0.n) home(false); else go(KIND); break;
    default: home(false);
  }
}
static void onSwipe(int d) {  // d 1: 다음, -1: 이전
  touchAt = millis();
  if (mode == HOME && S0.n > 1) flipCard(d);
  else if (mode == INPUT_ && S0.n > 1) flipCard(d);
  else if (mode == GOAL) { int p = page + d; if (p < 0) go(KIND); else if (p * 5 < kindSize(pickKind)) { page = p; go(GOAL); } }
  else if (numeric(mode)) numMove(d);
}
static void checkDay() {  // 날이 바뀌었는지
  if (!S0.n || (mode != EYES && mode != HOME && mode != INPUT_ && mode != MENU && mode != MISSED)) return;
  int t = today(); if (t == S0.seen) return;
  int from = S0.seen; S0.seen = t; late = 0; lateSplit = false;
  if (t > from) for (int i = 0; i < S0.n; i++) {
    Item &v = S0.it[i]; if (t < v.start || ended(v)) continue;
    if (GG(v).kind == COLLECT && t > due(v)) { late = imax(late, t - due(v)); v.pFrom = t; v.pDone = v.done; lateSplit = true; }
    if (GG(v).kind == DAILY) late = imax(late, t - imax(v.last, v.start - 1) - 1);
  }
  store(); cur = 0; sum = false;
  if (jump && t > from) { gap = t - from; go(NEXTDAY); } else if (late) go(MISSED); else home(false);
  jump = false;
}
static void tick() {
  checkDay();
  // 얼굴을 보이는 시간, 저절로 나온 글자가 떠 있는 시간, 사람이 만진 뒤 기다리는 시간
  const uint32_t FACE = 25000, PEEK = 6000, WAIT = 12000; uint32_t u = millis() - since, idle = millis() - touchAt;
  if (mode == WAKE && u > 3800) home(false);
  else if (mode == ASK && u > 4500) go(EYES);
  else if (mode == HAPPY && u > 1700) { if (told == 2) go(HOME); else if (!ended(sv()) && !(GG(sv()).kind == DAILY && !needs())) go(COUNT); else if (ended(sv())) { sum = false; party = true; go(HOME); } else home(false); }
  else if (mode == SAD && u > 2200) go(HOME);
  else if (mode == NEXTDAY && u > 2000) { if (late) go(MISSED); else home(false); }
  else if (mode == MISSED && u > 4000) home(false);
  else if (mode == COUNT && u > (told ? 2400 : 3500)) { if (told) home(false); else go(HOME); }
  else if (mode == PLANNED && u > 3000) home(false);
  else if (mode == FULL && u > 2500) go(GOAL);
  else if (mode == EYES && u > FACE) home(true);
  else if ((mode == MENU || mode == SLIPASK) && u > 20000) go(HOME);
  else if (mode == HOME && party && u > 4500) { party = false; home(false); }
  else if (mode == HOME && u > PEEK && idle > WAIT) go(EYES);
  else if (mode == INPUT_ && u > PEEK && idle > 25000) go(EYES);
  else if ((mode == KIND || mode == GOAL || mode == NUM || mode == NUM2 || mode == WHEN || mode == DROP) && u > 40000) go(EYES);
}
