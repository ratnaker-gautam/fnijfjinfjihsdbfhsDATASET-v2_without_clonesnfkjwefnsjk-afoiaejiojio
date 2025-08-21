//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct Pixel {
  int x;
  int y;
  char color;
} Pixel;

Pixel pixels[MAX_WIDTH * MAX_HEIGHT];

void drawPixel(Pixel pixel) {
  pixels[pixel.x * MAX_HEIGHT + pixel.y].color = pixel.color;
}

int main() {
  int i, j, k;
  Pixel pixel;

  // Initialize pixels
  for (i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    pixels[i].x = -1;
    pixels[i].y = -1;
    pixels[i].color = ' ';
  }

  // Draw a line from (0, 0) to (MAX_WIDTH, 0)
  for (i = 0; i < MAX_WIDTH; i++) {
    pixel.x = i;
    pixel.y = 0;
    pixel.color = '#';
    drawPixel(pixel);
  }

  // Draw a circle at (MAX_WIDTH / 2, MAX_HEIGHT / 2)
  pixel.x = MAX_WIDTH / 2;
  pixel.y = MAX_HEIGHT / 2;
  pixel.color = '*';
  drawPixel(pixel);

  // Display the ASCII art
  for (i = 0; i < MAX_HEIGHT; i++) {
    for (j = 0; j < MAX_WIDTH; j++) {
      printf("%c ", pixels[j * MAX_HEIGHT + i].color);
    }
    printf("\n");
  }

  return 0;
}