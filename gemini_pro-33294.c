//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define WIDTH 80
#define HEIGHT 25

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Define the neighborhood offsets
int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

// Create the game board
int board[WIDTH][HEIGHT];

// Initialize the game board
void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = DEAD;
    }
  }
}

// Display the game board
void display_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", board[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  int new_board[WIDTH][HEIGHT];

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Count the number of living neighbors
      int neighbors = 0;
      for (int k = 0; k < 8; k++) {
        int x = (i + dx[k] + WIDTH) % WIDTH;
        int y = (j + dy[k] + HEIGHT) % HEIGHT;
        neighbors += board[x][y];
      }

      // Apply the rules of the game
      if (board[i][j] == DEAD && neighbors == 3) {
        new_board[i][j] = ALIVE;
      } else if (board[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
        new_board[i][j] = DEAD;
      } else {
        new_board[i][j] = board[i][j];
      }
    }
  }

  // Copy the new board to the old board
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Randomly place some living cells on the board
  for (int i = 0; i < WIDTH * HEIGHT / 10; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    board[x][y] = ALIVE;
  }

  // Display the game board
  display_board();

  // Update the game board until the user presses any key
  while (getchar() != '\n') {
    update_board();
    display_board();
  }

  return 0;
}