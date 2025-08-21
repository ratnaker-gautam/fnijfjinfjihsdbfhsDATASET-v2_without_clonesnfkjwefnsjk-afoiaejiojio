//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

unsigned char pixels[WIDTH * HEIGHT * 3];

void draw_line(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = (dx > dy ? dx : -dy) / 2;
  int e2;

  while (1) {
    pixels[(y0 * WIDTH + x0) * 3 + 0] = r;
    pixels[(y0 * WIDTH + x0) * 3 + 1] = g;
    pixels[(y0 * WIDTH + x0) * 3 + 2] = b;

    if (x0 == x1 && y0 == y1) break;
    e2 = err;
    if (e2 > -dx) { err -= dy; x0 += sx; }
    if (e2 < dy) { err += dx; y0 += sy; }
  }
}

void draw_circle(int x0, int y0, int radius, unsigned char r, unsigned char g, unsigned char b) {
  int x = 0, y = radius;
  int dp = 1 - radius;

  while (x < y) {
    draw_line(x0 + x, y0 + y, x0 + x, y0 - y, r, g, b);
    draw_line(x0 - x, y0 + y, x0 - x, y0 - y, r, g, b);
    draw_line(x0 + y, y0 + x, x0 + y, y0 - x, r, g, b);
    draw_line(x0 - y, y0 + x, x0 - y, y0 - x, r, g, b);

    if (dp < 0) dp += 2 * x + 3;
    else {
      dp += 2 * (x - y) + 5;
      y--;
    }
    x++;
  }
}

int main() {
  memset(pixels, 0, sizeof(pixels));

  draw_circle(WIDTH / 2, HEIGHT / 2, 100, 255, 0, 0);
  draw_circle(WIDTH / 2, HEIGHT / 2, 50, 0, 255, 0);
  draw_circle(WIDTH / 2, HEIGHT / 2, 25, 0, 0, 255);

  FILE *fp = fopen("pixel_art.ppm", "wb");
  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(pixels, 1, sizeof(pixels), fp);
  fclose(fp);

  return 0;
}