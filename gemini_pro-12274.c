//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 4
#define NUM_PAIRS 8

// Two-dimensional array to represent the game grid
int grid[GRID_SIZE][GRID_SIZE];

// One-dimensional array to store the card values
int values[NUM_PAIRS * 2];

// Function to initialize the game grid
void init_grid() {
  // Initialize the grid with zeros
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Generate random card values
  srand(time(NULL));
  for (int i = 0; i < NUM_PAIRS * 2; i++) {
    values[i] = rand() % NUM_PAIRS + 1;
  }

  // Shuffle the card values
  for (int i = 0; i < NUM_PAIRS * 2; i++) {
    int r1 = rand() % (NUM_PAIRS * 2);
    int r2 = rand() % (NUM_PAIRS * 2);
    int temp = values[r1];
    values[r1] = values[r2];
    values[r2] = temp;
  }

  // Assign the card values to the grid
  int index = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = values[index];
      index++;
    }
  }
}

// Function to print the game grid
void print_grid() {
  printf("  ");
  for (int i = 0; i < GRID_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < GRID_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to get the user's input
void get_input(int *row, int *col) {
  printf("Enter the row and column of the card you want to flip: ");
  scanf("%d %d", row, col);
}

// Function to check if two cards match
int check_match(int row1, int col1, int row2, int col2) {
  return grid[row1][col1] == grid[row2][col2];
}

// Function to flip two cards
void flip_cards(int row1, int col1, int row2, int col2) {
  grid[row1][col1] = -grid[row1][col1];
  grid[row2][col2] = -grid[row2][col2];
}

// Function to check if the game is over
int check_game_over() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] > 0) {
        return 0;
      }
    }
  }
  return 1;
}

// Main game loop
int main() {
  init_grid();

  while (!check_game_over()) {
    print_grid();

    int row1, col1, row2, col2;
    get_input(&row1, &col1);
    get_input(&row2, &col2);

    if (check_match(row1, col1, row2, col2)) {
      flip_cards(row1, col1, row2, col2);
    } else {
      printf("No match. Try again.\n");
    }
  }

  printf("Congratulations! You win!\n");

  return 0;
}