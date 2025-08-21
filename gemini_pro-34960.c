//GEMINI-pro DATASET v1.0 Category: Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

char grid[WIDTH][HEIGHT];

int main() {
  srand(time(NULL));

  // Initialize the grid
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = ' ';
    }
  }

  // Generate the initial stars
  for (int i = 0; i < 100; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    grid[x][y] = '*';
  }

  // Main game loop
  while (1) {
    // Clear the screen
    system("clear");

    // Draw the grid
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", grid[j][i]);
      }
      printf("\n");
    }

    // Update the grid
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        if (grid[i][j] == '*') {
          // Calculate the new position of the star
          double x = i + cos(j / 10.0);
          double y = j + sin(i / 10.0);

          // Wrap the star around the screen if it goes off the edge
          if (x < 0) {
            x += WIDTH;
          } else if (x >= WIDTH) {
            x -= WIDTH;
          }
          if (y < 0) {
            y += HEIGHT;
          } else if (y >= HEIGHT) {
            y -= HEIGHT;
          }

          // Move the star to its new position
          grid[(int) x][(int) y] = '*';
          
          // Erase the old position of the star
          grid[i][j] = ' ';
        }
      }
    }

    // Sleep for a bit
    usleep(100000);
  }

  return 0;
}