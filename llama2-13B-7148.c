//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: artistic
// The Canvas of Creativity

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

// Colors of Inspiration

#define RED  0xFF0000
#define GREEN 0x00FF00
#define BLUE 0x0000FF
#define YELLOW 0xFFFF00

// Brushes of Imagination

#define BRUSH_SIZE 10
#define BRUSH_COLORS {RED, GREEN, BLUE, YELLOW}

// The Painter's Palette

int main() {

  // Create a canvas with random colors
  int canvas[WIDTH * HEIGHT];
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    canvas[i] = (rand() % 4) * 255;
  }

  // Define the brush size and color
  int brushSize = BRUSH_SIZE;
  int brushColor = (rand() % 4) * 255;

  // The Painter's Tools
  int x, y, direction;

  // Main Loop of Creativity
  while (1) {

    // Get the user's input
    printf("Enter a direction (N, S, E, W): ");
    scanf("%d", &direction);

    // Update the brush position
    x = (direction == 1) ? x + brushSize : x - brushSize;
    y = (direction == 2) ? y + brushSize : y - brushSize;

    // Check for boundary conditions
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
      continue;
    }

    // Paint the canvas with the brush color
    for (int i = x; i < x + brushSize; i++) {
      for (int j = y; j < y + brushSize; j++) {
        canvas[i * HEIGHT + j] = brushColor;
      }
    }

    // Display the canvas
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
      if (canvas[i] > 0) {
        printf("%d ", canvas[i]);
      }
    }
    printf("\n");

    // Wait for the user to press a key
    printf("Press a key to continue... ");
    getchar();
  }

  return 0;
}