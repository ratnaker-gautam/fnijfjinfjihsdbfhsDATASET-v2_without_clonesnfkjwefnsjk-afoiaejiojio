//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: minimalist
#include <stdio.h>
#include <math.h>
#include <complex.h>
#define WIDTH 640
#define HEIGHT 480
#define ITER 100
#define ZOOM 1
#define XOFF 0
#define YOFF 0
static void plot(int, int, double);
int main() {
  int x, y;
  double c_real, c_imag, z_real, z_imag, z_real2, z_imag2, tmp;
  FILE *fp;
  fp = fopen("fractal.pbm", "wb");
  fprintf(fp, "P5\n%i %i\n255\n", WIDTH, HEIGHT);
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      c_real = (x - WIDTH / 2) / (ZOOM * WIDTH / 2) + XOFF;
      c_imag = (y - HEIGHT / 2) / (ZOOM * HEIGHT / 2) + YOFF;
      z_real = c_real;
      z_imag = c_imag;
      z_real2 = z_real * z_real;
      z_imag2 = z_imag * z_imag;
      int n;
      for (n = 0; n < ITER; n++) {
        tmp = z_real2 - z_imag2 + c_real;
        z_imag = 2 * z_real * z_imag + c_imag;
        z_real = tmp;
        z_real2 = z_real * z_real;
        z_imag2 = z_imag * z_imag;
        if (z_real2 + z_imag2 > 4) {
          plot(x, HEIGHT - y - 1, (double)n / ITER);
          break;
        }
      }
      if (n == ITER) plot(x, HEIGHT - y - 1, 0.0);
    }
  }
  fclose(fp);
  return 0;
}
static void plot(int x, int y, double val) {
  static unsigned char color[256];
  static int init = 0;
  if (!init) {
    init = 1;
    for (int i = 0; i < 256; i++) {
      color[i] = i;
    }
  }
  fprintf(stderr, "%i\n", (int)(255 * val));
  fputc(color[(int)(255 * val)], stderr);  // stdout
}