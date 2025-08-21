//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 32

char canvas[WIDTH][HEIGHT];

void init_canvas() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      canvas[i][j] = ' ';
    }
  }
}

void draw_line(int x1, int y1, int x2, int y2) {
  int dx = x2 - x1;
  int dy = y2 - y1;

  if (abs(dx) > abs(dy)) {
    if (dx < 0) {
      dx = -dx;
      dy = -dy;
    }

    int step = dy / dx;

    for (int i = 0; i <= dx; i++) {
      int x = x1 + i;
      int y = y1 + i * step;

      canvas[x][y] = '*';
    }
  } else {
    if (dy < 0) {
      dx = -dx;
      dy = -dy;
    }

    int step = dx / dy;

    for (int i = 0; i <= dy; i++) {
      int x = x1 + i * step;
      int y = y1 + i;

      canvas[x][y] = '*';
    }
  }
}

void draw_circle(int x, int y, int radius) {
  for (int i = -radius; i <= radius; i++) {
    for (int j = -radius; j <= radius; j++) {
      if (i * i + j * j <= radius * radius) {
        canvas[x + i][y + j] = '*';
      }
    }
  }
}

void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
  draw_line(x1, y1, x2, y2);
  draw_line(x2, y2, x3, y3);
  draw_line(x3, y3, x1, y1);
}

void draw_square(int x, int y, int side) {
  for (int i = 0; i < side; i++) {
    for (int j = 0; j < side; j++) {
      canvas[x + i][y + j] = '*';
    }
  }
}

void print_canvas() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", canvas[j][i]);
    }

    printf("\n");
  }
}

int main() {
  init_canvas();

  draw_line(10, 10, 50, 10);
  draw_line(10, 20, 50, 20);
  draw_line(10, 30, 50, 30);

  draw_circle(32, 16, 10);

  draw_triangle(20, 20, 40, 20, 30, 40);

  draw_square(10, 10, 10);

  print_canvas();

  return 0;
}