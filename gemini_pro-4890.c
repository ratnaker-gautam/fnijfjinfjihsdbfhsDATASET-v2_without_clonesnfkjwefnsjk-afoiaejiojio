//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef unsigned char byte;

#define WIDTH 128
#define HEIGHT 128
#define MAX_COLORS 256

byte canvas[WIDTH * HEIGHT];
byte palette[MAX_COLORS][3];
int num_colors = 0;

void set_pixel(int x, int y, int color) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  canvas[x + y * WIDTH] = color;
}

void draw_line(int x0, int y0, int x1, int y1, int color) {
  int dx = abs(x1 - x0);
  int dy = abs(y1 - y0);
  int sx = (x0 < x1) ? 1 : -1;
  int sy = (y0 < y1) ? 1 : -1;
  int err = dx - dy;

  while (1) {
    set_pixel(x0, y0, color);

    if (x0 == x1 && y0 == y1) {
      break;
    }

    int e2 = 2 * err;

    if (e2 > -dy) {
      err -= dy;
      x0 += sx;
    }

    if (e2 < dx) {
      err += dx;
      y0 += sy;
    }
  }
}

void draw_circle(int x0, int y0, int radius, int color) {
  int x = radius;
  int y = 0;
  int err = 0;

  while (x >= y) {
    set_pixel(x0 + x, y0 + y, color);
    set_pixel(x0 - x, y0 + y, color);
    set_pixel(x0 + x, y0 - y, color);
    set_pixel(x0 - x, y0 - y, color);
    set_pixel(x0 + y, y0 + x, color);
    set_pixel(x0 - y, y0 + x, color);
    set_pixel(x0 + y, y0 - x, color);
    set_pixel(x0 - y, y0 - x, color);

    y++;

    err += 1 + 2 * y;

    if (2 * (err - x) + 1 > 0) {
      x--;
      err -= 1 - 2 * x;
    }
  }
}

int main() {
  memset(canvas, 0, sizeof(canvas));

  palette[0][0] = 255;
  palette[0][1] = 255;
  palette[0][2] = 255;

  palette[1][0] = 0;
  palette[1][1] = 0;
  palette[1][2] = 0;

  palette[2][0] = 255;
  palette[2][1] = 0;
  palette[2][2] = 0;

  palette[3][0] = 0;
  palette[3][1] = 255;
  palette[3][2] = 0;

  palette[4][0] = 0;
  palette[4][1] = 0;
  palette[4][2] = 255;

  palette[5][0] = 255;
  palette[5][1] = 255;
  palette[5][2] = 0;

  palette[6][0] = 255;
  palette[6][1] = 128;
  palette[6][2] = 0;

  palette[7][0] = 128;
  palette[7][1] = 255;
  palette[7][2] = 0;

  palette[8][0] = 0;
  palette[8][1] = 128;
  palette[8][2] = 255;

  palette[9][0] = 255;
  palette[9][1] = 128;
  palette[9][2] = 255;

  palette[10][0] = 128;
  palette[10][1] = 128;
  palette[10][2] = 128;

  palette[11][0] = 128;
  palette[11][1] = 0;
  palette[11][2] = 128;

  palette[12][0] = 128;
  palette[12][1] = 0;
  palette[12][2] = 0;

  palette[13][0] = 0;
  palette[13][1] = 128;
  palette[13][2] = 128;

  palette[14][0] = 128;
  palette[14][1] = 128;
  palette[14][2] = 255;

  palette[15][0] = 255;
  palette[15][1] = 128;
  palette[15][2] = 128;

  num_colors = 16;

  draw_circle(WIDTH / 2, HEIGHT / 2, 64, 15);

  FILE *fp = fopen("happy.ppm", "wb");

  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    byte color = canvas[i];

    fprintf(fp, "%c%c%c", palette[color][0], palette[color][1], palette[color][2]);
  }

  fclose(fp);

  return 0;
}