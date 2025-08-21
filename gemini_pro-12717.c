//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 64

unsigned char pixels[WIDTH * HEIGHT];

void draw(int x, int y, unsigned char color) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
  pixels[y * WIDTH + x] = color;
}

void draw_line(int x1, int y1, int x2, int y2, unsigned char color) {
  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);
  int sx = (x2 - x1) > 0 ? 1 : -1;
  int sy = (y2 - y1) > 0 ? 1 : -1;
  int err = dx - dy;

  while (1) {
    draw(x1, y1, color);

    if (x1 == x2 && y1 == y2) break;

    int e2 = 2 * err;
    if (e2 > -dy) { err -= dy; x1 += sx; }
    if (e2 < dx) { err += dx; y1 += sy; }
  }
}

void draw_circle(int x, int y, int radius, unsigned char color) {
  int x0 = x - radius;
  int y0 = y - radius;
  int x1 = x + radius;
  int y1 = y + radius;
  int dx = x1 - x0;
  int dy = y1 - y0;
  int err = dx - dy;

  while (1) {
    draw(x0, y0, color);
    draw(x0, y1, color);
    draw(x1, y0, color);
    draw(x1, y1, color);

    if (x0 == x1 && y0 == y1) break;

    int e2 = 2 * err;
    if (e2 > -dy) { err -= dy; x0++; x1--; }
    if (e2 < dx) { err += dx; y0++; y1--; }
  }
}

void draw_rectangle(int x1, int y1, int x2, int y2, unsigned char color) {
  draw_line(x1, y1, x2, y1, color);
  draw_line(x2, y1, x2, y2, color);
  draw_line(x2, y2, x1, y2, color);
  draw_line(x1, y2, x1, y1, color);
}

void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3, unsigned char color) {
  draw_line(x1, y1, x2, y2, color);
  draw_line(x2, y2, x3, y3, color);
  draw_line(x3, y3, x1, y1, color);
}

void draw_star(int x, int y, int radius, unsigned char color) {
  draw_line(x, y - radius, x, y + radius, color);
  draw_line(x - radius, y, x + radius, y, color);
  draw_line(x - radius, y - radius, x + radius, y + radius, color);
  draw_line(x - radius, y + radius, x + radius, y - radius, color);
}

void draw_heart(int x, int y, int radius, unsigned char color) {
  int x0 = x - radius;
  int y0 = y - radius;
  int x1 = x + radius;
  int y1 = y + radius;
  int dx = x1 - x0;
  int dy = y1 - y0;
  int err = dx - dy;

  while (1) {
    draw(x0, y0, color);
    draw(x0, y1, color);
    draw(x1, y0, color);
    draw(x1, y1, color);

    if (x0 == x1 && y0 == y1) break;

    int e2 = 2 * err;
    if (e2 > -dy) { err -= dy; x0++; x1--; }
    if (e2 < dx) { err += dx; y0++; y1--; }
  }

  draw_circle(x, y, radius / 2, color);
}

int main() {
  int i, j;

  memset(pixels, 0, sizeof(pixels));

  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      if (i < WIDTH / 2 && j < HEIGHT / 2) {
        draw(i, j, 0xFF);
      } else if (i >= WIDTH / 2 && j < HEIGHT / 2) {
        draw(i, j, 0x00);
      } else if (i < WIDTH / 2 && j >= HEIGHT / 2) {
        draw(i, j, 0x0F);
      } else {
        draw(i, j, 0xF0);
      }
    }
  }

  FILE *fp = fopen("pixel_art.ppm", "wb");
  fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
  for (i = 0; i < WIDTH * HEIGHT; i++) {
    fprintf(fp, "%d %d %d\n", pixels[i], pixels[i], pixels[i]);
  }
  fclose(fp);

  return 0;
}