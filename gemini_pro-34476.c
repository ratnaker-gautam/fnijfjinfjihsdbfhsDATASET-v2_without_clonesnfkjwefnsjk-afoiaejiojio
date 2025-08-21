//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

void draw_char(char c, int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
  printf("\033[%d;%dH%c", y + 1, x + 1, c);
}

void draw_string(char *s, int x, int y) {
  for (int i = 0; i < strlen(s); i++) {
    draw_char(s[i], x + i, y);
  }
}

void draw_box(int x1, int y1, int x2, int y2) {
  for (int x = x1; x <= x2; x++) {
    draw_char('-', x, y1);
    draw_char('-', x, y2);
  }
  for (int y = y1; y <= y2; y++) {
    draw_char('|', x1, y);
    draw_char('|', x2, y);
  }
}

void draw_filled_box(int x1, int y1, int x2, int y2) {
  for (int x = x1; x <= x2; x++) {
    for (int y = y1; y <= y2; y++) {
      draw_char(' ', x, y);
    }
  }
}

void draw_circle(int x, int y, int radius) {
  for (int dx = -radius; dx <= radius; dx++) {
    for (int dy = -radius; dy <= radius; dy++) {
      if (dx * dx + dy * dy <= radius * radius) {
        draw_char('o', x + dx, y + dy);
      }
    }
  }
}

void draw_filled_circle(int x, int y, int radius) {
  for (int dx = -radius; dx <= radius; dx++) {
    for (int dy = -radius; dy <= radius; dy++) {
      if (dx * dx + dy * dy <= radius * radius) {
        draw_char(' ', x + dx, y + dy);
      }
    }
  }
}

int main() {
  // Clear the screen
  printf("\033[2J");

  // Draw a box
  draw_box(10, 10, 30, 20);

  // Draw a filled box
  draw_filled_box(40, 10, 60, 20);

  // Draw a circle
  draw_circle(50, 50, 10);

  // Draw a filled circle
  draw_filled_circle(70, 50, 10);

  // Draw a string
  draw_string("Hello, ASCII art!", 20, 30);

  // Flush the buffer
  fflush(stdout);

  return 0;
}