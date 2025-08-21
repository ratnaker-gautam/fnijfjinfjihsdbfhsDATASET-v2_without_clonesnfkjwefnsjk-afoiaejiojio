//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
  // Define a 2D array to represent the grid.
  int grid[3][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9},
  };

  // Define a function to print the grid.
  void print_grid() {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }
  }

  // Define a function to check if the grid is full.
  bool is_grid_full() {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        if (grid[i][j] == 0) {
          return false;
        }
      }
    }
    return true;
  }

  // Define a function to check if the grid has a winner.
  bool has_winner() {
    // Check if any row has a winner.
    for (int i = 0; i < 3; i++) {
      if (grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2]) {
        return true;
      }
    }

    // Check if any column has a winner.
    for (int j = 0; j < 3; j++) {
      if (grid[0][j] == grid[1][j] && grid[1][j] == grid[2][j]) {
        return true;
      }
    }

    // Check if any diagonal has a winner.
    if (grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2]) {
      return true;
    }
    if (grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0]) {
      return true;
    }

    return false;
  }

  // Define a function to get the next player's move.
  int get_next_move() {
    int row, column;

    // Get the row and column from the user.
    printf("Enter the row and column of your move (1-3): ");
    scanf("%d %d", &row, &column);

    // Return the move as a single integer.
    return row * 3 + column;
  }

  // Define a function to make a move on the grid.
  void make_move(int move, int player) {
    // Get the row and column from the move.
    int row = move / 3;
    int column = move % 3;

    // Set the grid cell to the player's symbol.
    grid[row][column] = player;
  }

  // Define a function to play the game.
  void play_game() {
    // Initialize the game state.
    int player = 1; // Player 1 starts the game.
    bool game_over = false; // The game is not over yet.

    // Play the game until it is over.
    while (!game_over) {
      // Get the next player's move.
      int move = get_next_move();

      // Make the move on the grid.
      make_move(move, player);

      // Print the grid.
      print_grid();

      // Check if the game is over.
      if (is_grid_full() || has_winner()) {
        game_over = true;
      }

      // Switch to the other player.
      player = 3 - player;
    }

    // Print the winner.
    if (has_winner()) {
      printf("Player %d wins!\n", player);
    } else {
      printf("Tie game!\n");
    }
  }

  // Play the game.
  play_game();

  return 0;
}