//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100

int mandelbrot(double x, double y) {
  double real = 0, imag = 0;
  int iter = 0;

  while (iter < MAX_ITER && (real * real + imag * imag) < 4) {
    double temp = real * real - imag * imag + x;
    imag = 2 * real * imag + y;
    real = temp;
    iter++;
  }

  return iter;
}

void render(double xmin, double xmax, double ymin, double ymax) {
  FILE *fp = fopen("mandelbrot.ppm", "wb");

  fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      double cx = (xmin + x * (xmax - xmin) / (WIDTH - 1));
      double cy = (ymin + y * (ymax - ymin) / (HEIGHT - 1));
      int color = mandelbrot(cx, cy);

      if (color == MAX_ITER) {
        fprintf(fp, "0 0 0\n");
      } else {
        fprintf(fp, "%d %d %d\n", color % 8, color % 16, color % 32);
      }
    }
  }

  fclose(fp);
}

int main() {
  double xmin = -2.0, xmax = 1.0, ymin = -1.5, ymax = 1.5;
  render(xmin, xmax, ymin, ymax);

  return 0;
}