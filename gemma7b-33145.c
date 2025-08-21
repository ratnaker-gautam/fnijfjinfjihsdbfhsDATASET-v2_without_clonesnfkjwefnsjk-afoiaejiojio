//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80

typedef struct Pixel {
  int x, y;
  char color;
} Pixel;

Pixel pixels[MAX_WIDTH * MAX_WIDTH];

void draw_pixel(int x, int y, char color) {
  pixels[x * MAX_WIDTH + y].x = x;
  pixels[x * MAX_WIDTH + y].y = y;
  pixels[x * MAX_WIDTH + y].color = color;
}

void draw_line(int x1, int y1, int x2, int y2, char color) {
  int dx = x2 - x1;
  int dy = y2 - y1;
  int steps = abs(dx) + abs(dy);
  for (int i = 0; i < steps; i++) {
    int x = x1 + i * dx / steps;
    int y = y1 + i * dy / steps;
    draw_pixel(x, y, color);
  }
}

void draw_circle(int x, int y, int radius, char color) {
  for (int i = 0; i < radius; i++) {
    int dx = x - i;
    int dy = y - i;
    int distance = dx * dx + dy * dy;
    if (distance <= radius * radius) {
      draw_pixel(dx, dy, color);
    }
  }
}

int main() {
  draw_pixel(10, 10, 'R');
  draw_pixel(20, 20, 'G');
  draw_line(10, 10, 20, 20, 'B');
  draw_circle(15, 15, 5, 'Y');

  for (int i = 0; i < MAX_WIDTH * MAX_WIDTH; i++) {
    printf("%c", pixels[i].color);
  }

  return 0;
}