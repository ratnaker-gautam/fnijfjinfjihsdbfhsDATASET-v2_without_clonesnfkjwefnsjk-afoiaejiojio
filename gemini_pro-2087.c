//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

unsigned char pixel_data[WIDTH * HEIGHT * 3];

void draw_line(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = (dx>dy ? dx : -dy)/2, e2;

  while (1) {
    pixel_data[(y0 * WIDTH + x0) * 3] = r;
    pixel_data[(y0 * WIDTH + x0) * 3 + 1] = g;
    pixel_data[(y0 * WIDTH + x0) * 3 + 2] = b;

    if (x0 == x1 && y0 == y1) break;

    e2 = err;
    if (e2 > -dx) { err -= dy; x0 += sx; }
    if (e2 < dy) { err += dx; y0 += sy; }
  }
}

void draw_circle(int x0, int y0, int r, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2) {
  int x = 0, y = r;
  int d = 3 - 2 * r;

  while (y >= 0) {
    draw_line(x0 + x, y0 + y, x0 + x, y0 - y, r1, g1, b1);
    draw_line(x0 - x, y0 + y, x0 - x, y0 - y, r2, g2, b2);
    draw_line(x0 + y, y0 + x, x0 - y, y0 + x, r1, g1, b1);
    draw_line(x0 + y, y0 - x, x0 - y, y0 - x, r2, g2, b2);

    if (d < 0) d += 4 * x + 6;
    else { d += 4 * (x - y) + 10; y--; }
    x++;
  }
}

void draw_rectangle(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b) {
  for (int i = x0; i <= x1; i++) {
    for (int j = y0; j <= y1; j++) {
      pixel_data[(j * WIDTH + i) * 3] = r;
      pixel_data[(j * WIDTH + i) * 3 + 1] = g;
      pixel_data[(j * WIDTH + i) * 3 + 2] = b;
    }
  }
}

void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
  draw_line(x0, y0, x1, y1, r, g, b);
  draw_line(x1, y1, x2, y2, r, g, b);
  draw_line(x2, y2, x0, y0, r, g, b);
}

void save_ppm(const char *filename) {
  FILE *fp = fopen(filename, "wb");
  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(pixel_data, WIDTH * HEIGHT * 3, 1, fp);
  fclose(fp);
}

int main() {
  memset(pixel_data, 0, WIDTH * HEIGHT * 3);

  draw_rectangle(0, 0, WIDTH - 1, HEIGHT - 1, 255, 255, 255);
  draw_circle(WIDTH / 2, HEIGHT / 2, 50, 255, 0, 0, 0, 0, 0);
  draw_triangle(WIDTH / 2 - 50, HEIGHT / 2 + 50, WIDTH / 2 + 50, HEIGHT / 2 + 50, WIDTH / 2, HEIGHT / 2 - 50, 0, 255, 0);

  save_ppm("pixel_art.ppm");

  return 0;
}