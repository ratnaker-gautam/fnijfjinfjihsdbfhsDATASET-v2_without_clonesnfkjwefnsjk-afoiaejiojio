//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[WIDTH][HEIGHT];

int main() {
  srand(time(NULL));

  // Initialize the map
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      map[i][j] = '.';
    }
  }

  // Generate the space adventure
  for (int i = 0; i < 100; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int r = rand() % 4;

    switch (r) {
      case 0:
        // Asteroid
        map[x][y] = '*';
        break;
      case 1:
        // Ship
        map[x][y] = '^';
        break;
      case 2:
        // Planet
        map[x][y] = 'O';
        break;
      case 3:
        // Star
        map[x][y] = '+';
        break;
    }
  }

  // Print the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", map[j][i]);
    }
    printf("\n");
  }

  return 0;
}