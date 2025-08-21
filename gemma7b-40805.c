//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1

// Define the board structure
typedef struct Board {
  int board[BOARD_SIZE][BOARD_SIZE];
  int current_player;
  int game_status;
} Board;

// Function to initialize the board
void initialize_board(Board *board) {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      board->board[r][c] = EMPTY_SPOT;
    }
  }
  board->current_player = 1;
  board->game_status = 0;
}

// Function to play a move
void play_move(Board *board, int row, int column) {
  if (board->board[row][column] != EMPTY_SPOT) {
    return;
  }
  board->board[row][column] = board->current_player;
  board->current_player *= -1;
}

// Function to check if the game is over
int check_game_over(Board *board) {
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board->board[r][0] == board->board[r][1] && board->board[r][0] == board->board[r][2] && board->board[r][0] != EMPTY_SPOT) {
      return board->board[r][0] * 2;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board->board[0][c] == board->board[1][c] && board->board[0][c] == board->board[2][c] && board->board[0][c] != EMPTY_SPOT) {
      return board->board[0][c] * 2;
    }
  }

  // Check diagonals
  if (board->board[0][0] == board->board[1][1] && board->board[0][0] == board->board[2][2] && board->board[0][0] != EMPTY_SPOT) {
    return board->board[0][0] * 2;
  }

  // If all checks fail, the game continues
  return 0;
}

int main() {
  Board board;
  initialize_board(&board);

  // Play the game
  play_move(&board, 1, 1);
  play_move(&board, 0, 0);
  play_move(&board, 2, 2);
  play_move(&board, 1, 2);

  // Check if the game is over
  if (check_game_over(&board) != 0) {
    printf("Game over! The winner is: %d", check_game_over(&board));
  } else {
    printf("It's a draw!");
  }

  return 0;
}