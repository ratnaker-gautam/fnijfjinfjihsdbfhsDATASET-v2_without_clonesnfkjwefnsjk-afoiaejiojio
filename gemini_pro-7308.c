//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
char board[HEIGHT][WIDTH];

// The next generation of the game board
char next_board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '*' : ' ');
    }
    printf("\n");
  }
}

// Update the game board
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of living neighbors
      int count = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
              board[i + k][j + l]) {
            count++;
          }
        }
      }

      // Apply the rules of the game
      if (board[i][j]) { // Alive cell
        if (count == 2 || count == 3) {
          next_board[i][j] = 1; // Stays alive
        } else {
          next_board[i][j] = 0; // Dies
        }
      } else { // Dead cell
        if (count == 3) {
          next_board[i][j] = 1; // Comes to life
        } else {
          next_board[i][j] = 0; // Stays dead
        }
      }
    }
  }

  // Swap the game boards
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

int main() {
  // Initialize the game board
  init_board();

  // Run the game
  while (1) {
    // Print the game board
    print_board();

    // Update the game board
    update_board();

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}