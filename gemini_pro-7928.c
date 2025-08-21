//GEMINI-pro DATASET v1.0 Category: Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 4
#define NUM_COLORS 6
#define MAX_MOVES 100

// Game state
int grid[GRID_SIZE][GRID_SIZE];
int score;
int moves;

// Function prototypes
void initialize_grid();
void print_grid();
int check_move(int row, int col);
void make_move(int row, int col);
int check_win();
void print_win();

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game state
  initialize_grid();

  // Print the initial grid
  print_grid();

  // Get the player's move
  int row, col;
  printf("Enter your move (row, col): ");
  scanf("%d %d", &row, &col);

  // Check if the move is valid
  while (!check_move(row, col)) {
    printf("Invalid move. Try again: ");
    scanf("%d %d", &row, &col);
  }

  // Make the move
  make_move(row, col);

  // Check if the player has won
  if (check_win()) {
    print_win();
  } else {
    // Continue playing
    moves++;
    main();
  }

  return 0;
}

void initialize_grid() {
  // Fill the grid with random colors
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % NUM_COLORS;
    }
  }

  // Set the initial score and number of moves
  score = 0;
  moves = 0;
}

void print_grid() {
  // Print the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Print the score and number of moves
  printf("Score: %d\n", score);
  printf("Moves: %d\n", moves);
}

int check_move(int row, int col) {
  // Check if the row and column are within the grid
  if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
    return 0;
  }

  // Check if the square is empty
  if (grid[row][col] == -1) {
    return 0;
  }

  return 1;
}

void make_move(int row, int col) {
  // Set the square to empty
  grid[row][col] = -1;

  // Check if there are any adjacent squares of the same color
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      if (row + i >= 0 && row + i < GRID_SIZE && col + j >= 0 && col + j < GRID_SIZE && grid[row + i][col + j] == grid[row][col]) {
        count++;
      }
    }
  }

  // If there are at least three adjacent squares of the same color, remove them and add to the score
  if (count >= 3) {
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        if (i == 0 && j == 0) {
          continue;
        }
        if (row + i >= 0 && row + i < GRID_SIZE && col + j >= 0 && col + j < GRID_SIZE && grid[row + i][col + j] == grid[row][col]) {
          grid[row + i][col + j] = -1;
          score++;
        }
      }
    }
  }
}

int check_win() {
  // Check if the grid is empty
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] != -1) {
        return 0;
      }
    }
  }

  return 1;
}

void print_win() {
  // Print the winning message
  printf("You win!\n");
  printf("Score: %d\n", score);
  printf("Moves: %d\n", moves);
}