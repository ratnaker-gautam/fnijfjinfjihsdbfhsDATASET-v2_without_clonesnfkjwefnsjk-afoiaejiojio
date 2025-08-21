//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
  int x, y;
  char grid[WIDTH][HEIGHT];

  srand(time(NULL));

  // Generate the grid
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      grid[x][y] = (rand() % 100 < 20) ? '*' : ' ';
    }
  }

  // Place the player in the center of the grid
  x = WIDTH / 2;
  y = HEIGHT / 2;
  grid[x][y] = 'P';

  // Main game loop
  while (1) {
    // Display the grid
    for (y = 0; y < HEIGHT; y++) {
      for (x = 0; x < WIDTH; x++) {
        printf("%c", grid[x][y]);
      }
      printf("\n");
    }

    // Get the player's input
    char input = getchar();

    // Move the player
    switch (input) {
      case 'w':
        y--;
        break;
      case 's':
        y++;
        break;
      case 'a':
        x--;
        break;
      case 'd':
        x++;
        break;
    }

    // Check if the player has hit a wall
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
      printf("You have hit a wall.\n");
      break;
    }

    // Check if the player has collected a star
    if (grid[x][y] == '*') {
      printf("You have collected a star.\n");
      grid[x][y] = ' ';
    }
  }

  return 0;
}