//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define FONT_SIZE 20
#define LINE_WIDTH 50
#define BORDER_WIDTH 2

// Function to draw a line
void draw_line(int x1, int y1, int x2, int y2) {
  int i, j;
  for (i = x1; i <= x2; i++) {
    for (j = y1; j <= y2; j++) {
      printf("%c", ' ');
    }
    printf("\n");
  }
}

// Function to draw a rectangle
void draw_rectangle(int x, int y, int width, int height) {
  draw_line(x, y, x + width, y);
  draw_line(x, y + height, x + width, y + height);
  draw_line(x, y, x, y + height);
  draw_line(x + width, y, x + width, y + height);
}

// Function to draw a filled rectangle
void fill_rectangle(int x, int y, int width, int height) {
  for (int i = x; i <= x + width; i++) {
    for (int j = y; j <= y + height; j++) {
      printf("%c", ' ');
    }
    printf("\n");
  }
}

// Function to draw a circle
void draw_circle(int x, int y, int radius) {
  int i, j;
  for (i = x - radius; i <= x + radius; i++) {
    for (j = y - radius; j <= y + radius; j++) {
      if (((i * i) + (j * j)) <= (radius * radius)) {
        printf("%c", '*');
      } else {
        printf("%c", ' ');
      }
    }
    printf("\n");
  }
}

// Function to draw a filled circle
void fill_circle(int x, int y, int radius) {
  int i, j;
  for (i = x - radius; i <= x + radius; i++) {
    for (j = y - radius; j <= y + radius; j++) {
      if (((i * i) + (j * j)) <= (radius * radius)) {
        printf("%c", '*');
      }
    }
  }
}

// Function to draw a star
void draw_star(int x, int y, int points) {
  int i, j;
  for (i = 0; i < points; i++) {
    for (j = 0; j < points; j++) {
      if (i == j) {
        printf("%c", '*');
      } else {
        printf("%c", ' ');
      }
    }
    printf("\n");
  }
}

int main() {
  // Draw a line
  draw_line(10, 10, 50, 30);

  // Draw a rectangle
  draw_rectangle(20, 20, 30, 20);

  // Draw a filled rectangle
  fill_rectangle(30, 30, 40, 20);

  // Draw a circle
  draw_circle(40, 40, 20);

  // Draw a filled circle
  fill_circle(50, 50, 15);

  // Draw a star
  draw_star(60, 60, 8);

  return 0;
}