//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: Claude Shannon
#include <stdio.h>

int main() {
  int i, j, k, l, m, n;
  char c, d, e, f, g, h;
  float a, b;
  double x, y;

  i = 0;
  j = 1;
  k = 2;
  l = 3;
  m = 4;
  n = 5;

  c = 'a';
  d = 'b';
  e = 'c';
  f = 'd';
  g = 'e';
  h = 'f';

  a = 0.0;
  b = 1.0;
  x = 2.0;
  y = 3.0;

  printf("i = %d, j = %d, k = %d, l = %d, m = %d, n = %d\n", i, j, k, l, m, n);
  printf("c = %c, d = %c, e = %c, f = %c, g = %c, h = %c\n", c, d, e, f, g, h);
  printf("a = %f, b = %f, x = %f, y = %f\n", a, b, x, y);

  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      printf("* ");
    }
    printf("\n");
  }

  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      if (i == j) {
        printf("* ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }

  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      if (i + j == 9) {
        printf("* ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }

  return 0;
}