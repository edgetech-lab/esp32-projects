/* Secret knock: pure logic, no hardware. Also compiled on a PC by test_knock.c */
#ifndef KNOCK_H
#define KNOCK_H
#include <stdint.h>
#include <stdlib.h>

#define MAX_GAPS 8       /* up to 9 knocks */
#define LIMIT    600     /* ADC value that counts as a knock: set it with the debugger */
#define ECHO_MS  100     /* ignore the sensor this long after a knock */
#define END_MS   1000    /* silence this long = the knock is over */
#define SLACK    25      /* how wrong a gap may be, in % of the longest gap */

typedef struct { uint32_t gap[MAX_GAPS]; uint32_t n; } Rhythm;   /* n = number of gaps */

/* longest gap = 100, all others in % of it: slow or fast, the rhythm stays the same */
static void scale(const Rhythm *in, uint32_t out[MAX_GAPS]) {
  uint32_t longest = 1;
  for (uint32_t i = 0; i < in->n; i++) if (in->gap[i] > longest) longest = in->gap[i];
  for (uint32_t i = 0; i < in->n; i++) out[i] = in->gap[i] * 100 / longest;
}

static int match(const Rhythm *a, const Rhythm *b) {
  uint32_t x[MAX_GAPS], y[MAX_GAPS];
  if (a->n == 0 || a->n != b->n) return 0;
  scale(a, x); scale(b, y);
  for (uint32_t i = 0; i < a->n; i++) if (abs((int)x[i] - (int)y[i]) > SLACK) return 0;
  return 1;
}

static uint32_t count = 0, last = 0;     /* knocks so far, time of the last one */

/* call it again and again with the sensor value and the time; returns 1 when a rhythm is complete */
static int listen(Rhythm *r, uint32_t value, uint32_t now) {
  if (value > LIMIT && (count == 0 || now - last > ECHO_MS)) {
    if (count > 0 && count <= MAX_GAPS) r->gap[count - 1] = now - last;
    count++; last = now;
  }
  if (count > 0 && now - last > END_MS) {
    r->n = count - 1 > MAX_GAPS ? 0 : count - 1;
    count = 0; return 1;
  }
  return 0;
}
#endif
