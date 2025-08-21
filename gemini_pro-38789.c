//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define width 120
#define height 40
#define clr_screen() printf("\033[2J")
#define clr_line() printf("\033[K")
#define move_cursor(x, y) printf("\033[%d;%dH", y, x)

void draw_grid() {
  int i;

  // Draw horizontal lines
  for (i = 0; i < height; i++) {
    move_cursor(0, i);
    printf(".");
    move_cursor(width, i);
    printf(".");
  }

  // Draw vertical lines
  for (i = 0; i < width; i++) {
    move_cursor(i, 0);
    printf(",");
    move_cursor(i, height);
    printf(",");
  }

  // Set cursor to 0, 0
  move_cursor(0, 0);
}

void draw_fibonacci(int n) {
  int a = 0, b = 1, c, i;

  for (i = 0; i < n; i++) {
    c = a + b;
    a = b;
    b = c;

    move_cursor(c, i);
    printf("*");
  }
}

void clear_fibonacci(int n) {
  int i;

  for (i = 0; i < n; i++) {
    move_cursor(i, i);
    printf(" ");
  }
}

int main() {
  int n, i;

  draw_grid();

  for (i = 0; true; i++) {
    draw_fibonacci(i);
    sleep(1);
    clear_fibonacci(i);
  }

  return 0;
}