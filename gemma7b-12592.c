//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define MOVE_LIMIT 9

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                              {0, 0, 0},
                              {0, 0, 0}};

int is_board_full() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }

  return 1;
}

int get_available_move() {
  srand(time(NULL));
  int move = rand() % MOVE_LIMIT;

  while (board[move / BOARD_SIZE][move % BOARD_SIZE] != 0) {
    move = rand() % MOVE_LIMIT;
  }

  return move;
}

int main() {
  int player = 1;
  int game_over = 0;

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Game loop
  while (!game_over) {
    // Get the move
    int move = get_available_move();

    // Make the move
    board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

    // Check if the game is over
    game_over = is_board_full() || board[0][0] == player || board[0][1] == player || board[0][2] == player || board[1][0] == player || board[1][1] == player || board[1][2] == player || board[2][0] == player || board[2][1] == player || board[2][2] == player;

    // Next player
    player *= -1;
  }

  // Game over
  printf("Game Over!");

  return 0;
}