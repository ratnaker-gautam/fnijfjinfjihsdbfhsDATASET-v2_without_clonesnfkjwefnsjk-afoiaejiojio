//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: artistic
// Fractal Generation Program

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100
#define COLOR_R 0.5
#define COLOR_G 0.2
#define COLOR_B 0.8

// Functions
double mandelbrot(double x, double y) {
  double a = x;
  double b = y;
  int i;

  for (i = 0; i < MAX_ITER; i++) {
    double tmp = a * a - b * b;
    b = 2 * a * b + y;
    a = tmp + x;

    if (a * a + b * b > 4) {
      return i;
    }
  }

  return 0;
}

void plot(int x, int y) {
  double a = x - WIDTH / 2;
  double b = y - HEIGHT / 2;
  double c = mandelbrot(a, b);

  if (c == 0) {
    printf(".");
  } else {
    printf("#");
  }
}

int main() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      plot(x, y);
    }
    printf("\n");
  }
  return 0;
}