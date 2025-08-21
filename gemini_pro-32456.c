//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 80
#define MAX_Y 25
#define MAX_STEPS 100

void initWorld(int world[][MAX_Y]) {
  for (int y = 0; y < MAX_Y; y++) {
    for (int x = 0; x < MAX_X; x++) {
      world[x][y] = 0;
    }
  }
}

void printWorld(int world[][MAX_Y]) {
  for (int y = 0; y < MAX_Y; y++) {
    for (int x = 0; x < MAX_X; x++) {
      if (world[x][y] == 0) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

int main() {
  int world[MAX_X][MAX_Y];
  int x, y, steps;

  // Initalize the random number generator
  srand(time(NULL));

  // Initialize the world
  initWorld(world);

  // Create the starting position
  x = rand() % MAX_X;
  y = rand() % MAX_Y;
  world[x][y] = 1;

  // Game loop
  for (steps = 0; steps < MAX_STEPS; steps++) {
    // Check if the user has won
    if (x == MAX_X - 1 && y == MAX_Y - 1) {
      printf("You win!\n");
      break;
    }

    // Check if the user has lost
    if (world[x][y] == 1) {
      printf("You lose!\n");
      break;
    }

    // Check if the user has encountered an obstacle
    int obstacle = rand() % 4;
    if (obstacle == 0 && x > 0) {
      x--;
    } else if (obstacle == 1 && x < MAX_X - 1) {
      x++;
    } else if (obstacle == 2 && y > 0) {
      y--;
    } else if (obstacle == 3 && y < MAX_Y - 1) {
      y++;
    }

    // Mark the current position as visited
    world[x][y] = 1;

    // Print the world
    printWorld(world);
  }

  // Game over message
  if (steps == MAX_STEPS) {
    printf("Game over!\n");
  }

  return 0;
}