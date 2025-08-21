//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Claude Shannon
/*
 * Table Game in the style of Claude Shannon
 *
 * This program simulates a table game in which two players take turns
 * placing stones on a board. The first player to get four stones in a row
 * wins the game.
 *
 * The board is represented by a 6x6 array of characters. Each cell can be
 * empty (' '), contain a stone for player 1 ('X'), or contain a stone
 * for player 2 ('O').
 *
 * The players take turns placing stones on the board. Player 1 always
 * places stones in the top row, while player 2 always places stones in the
 * bottom row.
 *
 * The game ends when one of the players gets four stones in a row.
 */

#include <stdio.h>
#include <stdlib.h>

// The board is represented by a 6x6 array of characters.
char board[6][6];

// The current player.
int player;

// The number of stones in a row needed to win.
int win_length;

// Initialize the board.
void init_board() {
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 6; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the board.
void print_board() {
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 6; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if a player has won.
int check_win() {
  // Check for a horizontal win.
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == board[i][j+1] && board[i][j+1] == board[i][j+2] && board[i][j+2] == board[i][j+3]) {
        return 1;
      }
    }
  }

  // Check for a vertical win.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 6; j++) {
      if (board[i][j] == board[i+1][j] && board[i+1][j] == board[i+2][j] && board[i+2][j] == board[i+3][j]) {
        return 1;
      }
    }
  }

  // Check for a diagonal win.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == board[i+1][j+1] && board[i+1][j+1] == board[i+2][j+2] && board[i+2][j+2] == board[i+3][j+3]) {
        return 1;
      }
    }
  }

  for (int i = 0; i < 3; i++) {
    for (int j = 3; j < 6; j++) {
      if (board[i][j] == board[i+1][j-1] && board[i+1][j-1] == board[i+2][j-2] && board[i+2][j-2] == board[i+3][j-3]) {
        return 1;
      }
    }
  }

  // No winner yet.
  return 0;
}

// Get the next move from the player.
int get_move() {
  int move;

  // Get the player's move.
  printf("Player %d, enter your move: ", player);
  scanf("%d", &move);

  // Validate the player's move.
  while (move < 1 || move > 6 || board[0][move-1] != ' ') {
    printf("Invalid move. Please enter a number between 1 and 6: ");
    scanf("%d", &move);
  }

  // Return the player's move.
  return move;
}

// Make a move.
void make_move(int move) {
  // Place a stone on the board.
  if (player == 1) {
    board[0][move-1] = 'X';
  } else {
    board[5][move-1] = 'O';
  }
}

// Play the game.
void play_game() {
  // Initialize the board.
  init_board();

  // Set the current player.
  player = 1;

  // Set the number of stones in a row needed to win.
  win_length = 4;

  // Play the game until someone wins.
  while (!check_win()) {
    // Get the next move from the player.
    int move = get_move();

    // Make the move.
    make_move(move);

    // Switch to the other player.
    player = 3 - player;
  }

  // Print the board.
  print_board();

  // Announce the winner.
  printf("Player %d wins!\n", player);
}

// Main function.
int main() {
  // Play the game.
  play_game();

  return 0;
}