//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
// Linus Torvalds style fractal generation
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 1000
#define MIN_RADIUS 0.1
#define MAX_RADIUS 2.0
#define EPSILON 0.0001

typedef struct {
  double x, y;
} Complex;

Complex add(Complex a, Complex b) {
  return (Complex){a.x + b.x, a.y + b.y};
}

Complex mul(Complex a, Complex b) {
  return (Complex){a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x};
}

double mag(Complex z) {
  return sqrt(z.x * z.x + z.y * z.y);
}

double dist(Complex a, Complex b) {
  return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

int main() {
  Complex c, z;
  int iter;
  double r;

  c.x = 0.0;
  c.y = 0.0;
  z.x = 0.0;
  z.y = 0.0;
  iter = 0;
  r = 0.0;

  while (iter < MAX_ITER && r > EPSILON) {
    z = add(mul(z, z), c);
    r = mag(z);
    iter++;
  }

  if (iter == MAX_ITER) {
    printf("Maximum iterations reached.\n");
  } else {
    printf("Escape time: %d\n", iter);
  }

  return 0;
}