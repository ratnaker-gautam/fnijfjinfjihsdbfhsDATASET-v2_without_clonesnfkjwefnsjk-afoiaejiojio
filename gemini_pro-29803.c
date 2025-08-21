//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

char pixels[WIDTH][HEIGHT];

int main() {
  // Clear the pixels array
  memset(pixels, 0, sizeof(pixels));

  // Draw a line
  for (int x = 0; x < WIDTH; x++) {
    pixels[x][HEIGHT / 2] = 1;
  }

  // Draw a circle
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if ((x - WIDTH / 2) * (x - WIDTH / 2) + (y - HEIGHT / 2) * (y - HEIGHT / 2) < WIDTH * WIDTH / 4) {
        pixels[x][y] = 1;
      }
    }
  }

  // Draw a triangle
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (y < WIDTH - x) {
        pixels[x][y] = 1;
      }
    }
  }

  // Draw a star
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if ((x - WIDTH / 2) * (x - WIDTH / 2) + (y - HEIGHT / 2) * (y - HEIGHT / 2) < WIDTH * WIDTH / 4 ||
          (x - WIDTH / 2) * (x - WIDTH / 2) + (y - HEIGHT / 2) * (y - HEIGHT / 2) > WIDTH * WIDTH / 16) {
        pixels[x][y] = 1;
      }
    }
  }

  // Print the pixels array
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", pixels[x][y] ? '*' : ' ');
    }
    printf("\n");
  }

  return 0;
}