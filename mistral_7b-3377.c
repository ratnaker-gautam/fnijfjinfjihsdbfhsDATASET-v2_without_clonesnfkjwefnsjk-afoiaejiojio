//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 8
#define HEIGHT 8

char image[HEIGHT][WIDTH] = {
  {'.', '.', '.', '.', '.', '.', '.', '.'},
  {'#', '#', '#', '#', '#', '#', '#', '#'},
  {'.', '.', '.', '.', '.', '.', '.', '.'},
  {'#', '#', '#', '#', '#', '#', '#', '#'},
  {'.', '.', '.', '.', '.', '.', '.', '.'},
  {'#', '#', '#', '#', '#', '#', '#', '#'},
  {'.', '.', '.', '.', '.', '.', '.', '.'},
  {'#', '#', '#', '#', '#', '#', '#', '#'}
};

char ascii_chars[128] = {
  '.', ':', '*', 'o', 'x', '+', '#', '%', '@'
};

void convert_image_to_ascii(int x, int y, int width, int height, int scale) {
  int i, j, pixel_value;

  for (i = y; i < y + height; i++) {
    for (j = x; j < x + width; j++) {
      pixel_value = image[i - y][j - x];

      if (pixel_value > -1 && pixel_value < 128) {
        printf("%c", ascii_chars[pixel_value / scale]);
      }
    }

    printf("\n");
  }
}

int main() {
  int x = 0, y = 0, scale = 10;

  printf("Image:\n");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", image[i][j]);
    }

    printf("\n");
  }

  printf("\nASCII Art:\n");
  convert_image_to_ascii(x, y, WIDTH, HEIGHT, scale);

  return 0;
}