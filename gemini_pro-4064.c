//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 50

int main(void) {
  char *canvas = malloc(WIDTH * HEIGHT);
  if (canvas == NULL) {
    return 1;
  }

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      canvas[y * WIDTH + x] = ' ';
    }
  }

  // Draw a circle
  int radius = 10;
  int center_x = WIDTH / 2;
  int center_y = HEIGHT / 2;
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if ((x - center_x) * (x - center_x) + (y - center_y) * (y - center_y) <=
          radius * radius) {
        canvas[y * WIDTH + x] = '*';
      }
    }
  }

  // Draw a square
  int side_length = 20;
  int top_left_x = 10;
  int top_left_y = 10;
  for (int y = 0; y < side_length; y++) {
    for (int x = 0; x < side_length; x++) {
      canvas[(top_left_y + y) * WIDTH + (top_left_x + x)] = '#';
    }
  }

  // Print the canvas
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      putchar(canvas[y * WIDTH + x]);
    }
    putchar('\n');
  }

  free(canvas);
  return 0;
}