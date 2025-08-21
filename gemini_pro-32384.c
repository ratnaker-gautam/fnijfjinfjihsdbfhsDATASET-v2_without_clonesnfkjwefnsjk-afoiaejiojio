//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board dimensions
#define WIDTH 80
#define HEIGHT 25

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Create the game board
int board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = DEAD;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

// Get the number of live neighbors of a cell
int get_live_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int nx = x + i;
      int ny = y + j;
      if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && board[nx][ny] == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

// Update the game board
void update_board() {
  int new_board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int live_neighbors = get_live_neighbors(i, j);
      if (board[i][j] == ALIVE) {
        if (live_neighbors < 2 || live_neighbors > 3) {
          new_board[i][j] = DEAD;
        } else {
          new_board[i][j] = ALIVE;
        }
      } else {
        if (live_neighbors == 3) {
          new_board[i][j] = ALIVE;
        } else {
          new_board[i][j] = DEAD;
        }
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Randomly populate the game board with live cells
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (rand() % 10 < 5) {
        board[i][j] = ALIVE;
      }
    }
  }

  // Print the initial game board
  print_board();

  // Loop until the user presses the 'q' key
  while (1) {
    // Update the game board
    update_board();

    // Print the updated game board
    print_board();

    // Sleep for a short period of time
    usleep(100000);

    // Check if the user has pressed the 'q' key
    if (getchar() == 'q') {
      break;
    }
  }

  return 0;
}