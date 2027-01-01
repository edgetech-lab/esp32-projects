/* PC test of knock.h: fake sensor with a ring of 30 ms after each knock */
#include <stdio.h>
#include "knock.h"
static uint32_t T = 1000;
static int play(Rhythm *r, const int *g, int n, int pct) {          /* returns 1 if a rhythm came out */
  uint32_t k[12]; k[0] = T + 50; for (int i = 0; i < n; i++) k[i + 1] = k[i] + g[i] * pct / 100;
  for (uint32_t t = T; t < k[n] + 1700; t++) { uint32_t v = 8; for (int i = 0; i <= n; i++) if (t >= k[i] && t < k[i] + 30) v = 1900;
    if (listen(r, v, t)) { T = t + 200; return 1; } } T = k[n] + 1900; return 0; }
int main(void) { Rhythm s = { { 300, 600, 300, 300 }, 4 }, r; int ok = 1;
  struct { const char *name; int g[8], n, pct, want; } c[] = { {"right",{300,600,300,300},4,100,1}, {"video no. 1",{300,600,600},3,100,0}, {"video no. 2",{300,600,300,300},4,135,1}, {"video no. 3",{300,600,600,300},4,100,0}, {"same, slower",{300,600,300,300},4,150,1}, {"same, faster",{300,600,300,300},4,70,1},
    {"a bit off",{340,560,280,330},4,100,1}, {"one knock less",{300,600,300},3,100,0}, {"wrong beat",{600,300,300,300},4,100,0}, {"all equal",{300,300,300,300},4,100,0}, {"single knock",{0},0,100,0} };
  for (unsigned i = 0; i < sizeof c / sizeof *c; i++) { int d = play(&r, c[i].g, c[i].n, c[i].pct), m = d && match(&r, &s); printf("%-15s done %d  opens %d  %s\n", c[i].name, d, m, m == c[i].want ? "ok" : "WRONG"); ok &= m == c[i].want; }
  return !ok; }
