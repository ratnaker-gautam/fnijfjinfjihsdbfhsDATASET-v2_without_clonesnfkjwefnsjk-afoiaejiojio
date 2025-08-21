//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
  double x, y;
} complex;

complex add(complex a, complex b) {
  return (complex){a.x + b.x, a.y + b.y};
}

complex mult(complex a, complex b) {
  return (complex){a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x};
}

void draw(complex c) {
  int x, y, i;
  double zr, zi, tr, ti;
  zr = 0.0;
  zi = 0.0;
  tr = 0.0;
  ti = 0.0;
  for (i = 0; i < 256; i++) {
    tr = zr * zr - zi * zi + c.x;
    ti = 2 * zr * zi + c.y;
    zr = tr;
    zi = ti;
    if (zr * zr + zi * zi > 4.0) {
      break;
    }
  }
  //printf("%d\n", i);
  x = (i * WIDTH) / 256;
  y = (i * HEIGHT) / 256;
  printf("\033[%d;%dH%c", y, x, i % 16);
}

int main() {
  int i, j;
  double step = 0.005;
  complex c;
  for (i = 0; i < WIDTH; i++) {
    c.x = -2.0 + i * step;
    for (j = 0; j < HEIGHT; j++) {
      c.y = 1.0 - j * step;
      draw(c);
    }
  }
  return 0;
}