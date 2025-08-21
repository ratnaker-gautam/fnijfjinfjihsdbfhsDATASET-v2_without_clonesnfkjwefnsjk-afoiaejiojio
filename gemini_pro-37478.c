//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: imaginative
// A constellation of asterisks, dancing in the night sky.

#include <stdio.h>

int main() {
  // Define the canvas size.
  const int WIDTH = 80;
  const int HEIGHT = 25;

  // Create a 2D array to represent the canvas.
  char canvas[HEIGHT][WIDTH];

  // Initialize the canvas with spaces.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      canvas[i][j] = ' ';
    }
  }

  // Draw a random distribution of stars.
  for (int i = 0; i < 1000; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    canvas[y][x] = '*';
  }

  // Draw a constellation of Orion.
  // Orion's belt
  canvas[12][30] = '*';
  canvas[12][31] = '*';
  canvas[12][32] = '*';

  // Orion's sword
  canvas[15][31] = '*';
  canvas[16][30] = '*';
  canvas[17][31] = '*';
  canvas[18][32] = '*';

  // Orion's head
  canvas[10][35] = '*';
  canvas[11][34] = '*';
  canvas[11][36] = '*';
  canvas[12][33] = '*';
  canvas[12][37] = '*';
  canvas[13][32] = '*';
  canvas[13][38] = '*';

  // Orion's shoulders
  canvas[8][33] = '*';
  canvas[8][37] = '*';
  canvas[9][32] = '*';
  canvas[9][38] = '*';

  // Orion's feet
  canvas[14][29] = '*';
  canvas[14][33] = '*';
  canvas[15][28] = '*';
  canvas[15][34] = '*';

  // Print the canvas to the console.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", canvas[i][j]);
    }
    printf("\n");
  }

  return 0;
}