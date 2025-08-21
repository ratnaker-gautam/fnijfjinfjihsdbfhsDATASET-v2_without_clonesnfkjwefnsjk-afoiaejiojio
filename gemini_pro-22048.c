//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 256

double cxmin;
double cxmax;
double cymin;
double cymax;

void mandelbrot(double complex c, int *count) {
  double complex z = 0;
  int i;
  for (i = 0; fabs(z) < 2 && i < MAX_ITER; i++) {
    z = z * z + c;
  }
  *count = i;
}

int main() {
  int x, y;
  int count;
  FILE *fp;

  cxmin = -2.5;
  cxmax = 1.5;
  cymin = -1.5;
  cymax = 1.5;

  fp = fopen("mandelbrot.pgm", "w");
  fprintf(fp, "P2\n%d %d\n255\n", WIDTH, HEIGHT);

  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      double cx = cxmin + (cxmax - cxmin) * x / WIDTH;
      double cy = cymin + (cymax - cymin) * y / HEIGHT;
      double complex c = cx + cy * I;
      mandelbrot(c, &count);
      fprintf(fp, "%d ", count);
    }
    fprintf(fp, "\n");
  }

  fclose(fp);

  return 0;
}