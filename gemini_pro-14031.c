//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <complex.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 1280
#define HEIGHT 960
#define MAX_ITER 255

unsigned char palette[MAX_ITER];
double zoom = 1;
double offset_x = -0.5, offset_y = 0;

void create_palette() {
  int i;
  for (i = 0; i < MAX_ITER; i++) {
    palette[i] = (unsigned char)(255 * i / MAX_ITER);
  }
}

int mandelbrot(double cx, double cy) {
  int i = 0;
  double zx = cx, zy = cy;
  while (zx * zx + zy * zy < 4 && i < MAX_ITER) {
    double tmp = zx * zx - zy * zy + cx;
    zy = 2 * zx * zy + cy;
    zx = tmp;
    i++;
  }
  return i;
}

void render_mandelbrot() {
  FILE *fp = fopen("mandelbrot.ppm", "wb");
  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  int x, y;
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      double cx = (x - WIDTH / 2) / zoom + offset_x;
      double cy = (y - HEIGHT / 2) / zoom + offset_y;
      int i = mandelbrot(cx, cy);
      fwrite(&palette[i], sizeof(unsigned char), 1, fp);
      fwrite(&palette[i], sizeof(unsigned char), 1, fp);
      fwrite(&palette[i], sizeof(unsigned char), 1, fp);
    }
  }
  fclose(fp);
}

int main() {
  create_palette();
  render_mandelbrot();
  return 0;
}