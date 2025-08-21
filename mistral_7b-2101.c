//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void mortg(float p, float r, float t, int m, float i) {
  float x, s, c, l, t1, t2, z;

  x = (r * pow(1 + r, t)) / (pow(1 + r, t) - 1);
  s = p * x;

  c = p;
  for (int y = 1; y <= m * 12; y++) {
    l = c * r / (1 + r);
    z = s - l;

    if (y <= m * 12 - t1 && y >= m * 12 - t2) {
      printf("Payment %d: %f\n", y, z + i);
    }

    t1++;
    t2 += m;
    c -= l;
  }
}

int main(int argc, char *argv[]) {
  char *a, *b, *c, *d, *e, *f;
  float pr, rr, tt, mm, ii;

  if (argc != 6) {
    printf("Usage: %s <principal> <rate> <term> <months> <insurance>\n", argv[0]);
    exit(1);
  }

  a = strtok(argv[1], ".");
  pr = atof(a);

  b = strtok(NULL, " ");
  rr = atof(b) / 100 / 12;

  c = strtok(NULL, " ");
  tt = atof(c);

  d = strtok(NULL, " ");
  mm = atof(d);

  e = strtok(NULL, " ");
  ii = atof(e);

  mortg(pr, rr, tt / 12, mm, ii);

  return 0;
}