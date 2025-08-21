//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600

char canvas[WIDTH][HEIGHT];

void clear() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      canvas[x][y] = ' ';
    }
  }
}

void draw_line(int x0, int y0, int x1, int y1) {
  int dx = abs(x1 - x0);
  int dy = abs(y1 - y0);
  int sx = (x0 < x1) ? 1 : -1;
  int sy = (y0 < y1) ? 1 : -1;
  int err = dx - dy;

  while (true) {
    canvas[x0][y0] = '*';
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= -dx) { err -= dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

void draw_circle(int cx, int cy, int radius) {
  int x = 0;
  int y = radius;
  int d = 3 - 2 * radius;

  while (y >= x) {
    canvas[cx + x][cy + y] = '*';
    canvas[cx + x][cy - y] = '*';
    canvas[cx - x][cy + y] = '*';
    canvas[cx - x][cy - y] = '*';
    canvas[cx + y][cy + x] = '*';
    canvas[cx + y][cy - x] = '*';
    canvas[cx - y][cy + x] = '*';
    canvas[cx - y][cy - x] = '*';

    if (d < 0) {
      d += 4 * x + 6;
    } else {
      d += 4 * (x - y) + 10;
      y--;
    }
    x++;
  }
}

void draw_rectangle(int x0, int y0, int width, int height) {
  for (int y = y0; y < y0 + height; y++) {
    for (int x = x0; x < x0 + width; x++) {
      canvas[x][y] = '*';
    }
  }
}

void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2) {
  draw_line(x0, y0, x1, y1);
  draw_line(x1, y1, x2, y2);
  draw_line(x2, y2, x0, y0);
}

void draw_text(char* text, int x, int y) {
  int i = 0;
  while (text[i] != '\0') {
    canvas[x + i][y] = text[i];
    i++;
  }
}

void save_ppm(char* filename) {
  FILE* f = fopen(filename, "wb");
  fprintf(f, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      fputc(canvas[x][y], f);
    }
  }
  fclose(f);
}

int main() {
  clear();
  draw_line(100, 100, 200, 200);
  draw_circle(300, 300, 50);
  draw_rectangle(400, 400, 100, 50);
  draw_triangle(500, 500, 550, 550, 600, 500);
  draw_text("Hello, world!", 100, 50);
  save_ppm("output.ppm");
  return 0;
}