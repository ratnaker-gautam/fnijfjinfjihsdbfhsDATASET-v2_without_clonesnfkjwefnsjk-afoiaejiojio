//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The main function, where the madness begins...
int main() {
  // A seed of chaos, to set the stage for our surreal dance
  srand(time(NULL));

  // Our canvas, a realm of endless possibilities
  int canvas[10][10];

  // The ephemeral brushstrokes, painting a mosaic of dreams
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      canvas[i][j] = rand() % 100;
    }
  }

  // Recurse through the canvas, a labyrinth of patterns and colors
  recursive_explorer(canvas, 0, 0, 10, 10);

  // The canvas, transformed by the surreal dance, now whispers its secrets
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%3d ", canvas[i][j]);
    }
    printf("\n");
  }

  return 0;
}

// A recursive wanderer, traversing the canvas and leaving its mark
void recursive_explorer(int canvas[][10], int x, int y, int w, int h) {
  // Check if we've reached the boundaries of the canvas
  if (x < 0 || x >= w || y < 0 || y >= h) {
    return;
  }

  // The heart of the recursion, where chaos reigns supreme
  int direction = rand() % 4;
  switch (direction) {
    case 0: // Up
      recursive_explorer(canvas, x, y - 1, w, h);
      canvas[x][y] = (canvas[x][y] + canvas[x][y - 1]) / 2;
      break;
    case 1: // Right
      recursive_explorer(canvas, x + 1, y, w, h);
      canvas[x][y] = (canvas[x][y] + canvas[x + 1][y]) / 2;
      break;
    case 2: // Down
      recursive_explorer(canvas, x, y + 1, w, h);
      canvas[x][y] = (canvas[x][y] + canvas[x][y + 1]) / 2;
      break;
    case 3: // Left
      recursive_explorer(canvas, x - 1, y, w, h);
      canvas[x][y] = (canvas[x][y] + canvas[x - 1][y]) / 2;
      break;
  }
}