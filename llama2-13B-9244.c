//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// This program generates a random maze and prints it to the screen

#define ROWS 20
#define COLS 30
#define WALL_THICKNESS 2
#define CELL_SIZE 30

// Function to generate a random maze
void generate_maze() {
  int i, j, k, row, col;
  char wall[ROWS][COLS];

  // Initialize the maze with walls
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      wall[i][j] = 1;
    }
  }

  // Randomly remove walls to create pathways
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (rand() % 100 < 50) {
        wall[i][j] = 0;
      }
    }
  }

  // Print the maze to the screen
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (wall[i][j] == 1) {
        printf("W ");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL)); // Seed the random number generator

  // Call the generate_maze function to create the maze
  generate_maze();

  // Wait for the user to press a key
  getchar();

  return 0;
}