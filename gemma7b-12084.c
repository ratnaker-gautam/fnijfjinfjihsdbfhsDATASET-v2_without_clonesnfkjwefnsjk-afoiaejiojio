//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};

int is_board_full() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }

  return 1;
}

int get_available_move() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return i * BOARD_SIZE + j;
      }
    }
  }

  return -1;
}

void make_move(int move) {
  board[move / BOARD_SIZE][move % BOARD_SIZE] = 'O';
}

int main() {
  char player = 'X';
  int move, i, j, game_over = 0;

  // Initialize the board
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Game loop
  while (!game_over) {
    // Get the move
    move = get_available_move();

    // Make the move
    if (move != -1) {
      make_move(move);
    }

    // Check if the game is over
    game_over = is_board_full() || board[0][0] == player || board[0][1] == player || board[0][2] == player || board[1][0] == player || board[1][1] == player || board[1][2] == player || board[2][0] == player || board[2][1] == player || board[2][2] == player;
  }

  // Game over
  printf("Game over!\n");

  return 0;
}