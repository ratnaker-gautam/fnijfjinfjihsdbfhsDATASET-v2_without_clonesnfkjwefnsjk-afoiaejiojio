//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 3
#define EMPTY_SPOT -1

int main() {
  int board[MAX_SIZE][MAX_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

  int player = 1;
  int move_count = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Loop until the game is over
  while (!check_win(board, player) && move_count < MAX_SIZE * MAX_SIZE) {
    // Get the player's move
    int move = get_move(board);

    // Place the player's mark on the board
    board[move / MAX_SIZE][move % MAX_SIZE] = player;

    // Increment the move count
    move_count++;
  }

  // Check if the player won or if it was a draw
  if (check_win(board, player)) {
    printf("Player %d won!", player);
  } else if (move_count == MAX_SIZE * MAX_SIZE) {
    printf("It's a draw!");
  } else {
    printf("Error!");
  }

  return 0;
}

int check_win(int **board, int player) {
  // Check for a win in the rows
  for (int i = 0; i < MAX_SIZE; i++) {
    if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
      return 1;
    }
  }

  // Check for a win in the columns
  for (int j = 0; j < MAX_SIZE; j++) {
    if (board[j][0] == player && board[j][1] == player && board[j][2] == player) {
      return 1;
    }
  }

  // Check for a win in the diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  } else if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  }

  // If there has not been a win, return 0
  return 0;
}

int get_move(int **board) {
  // Get a random move
  int move = rand() % (MAX_SIZE * MAX_SIZE);

  // If the move is not valid, get another move
  while (!valid_move(board, move)) {
    move = rand() % (MAX_SIZE * MAX_SIZE);
  }

  // Return the move
  return move;
}

int valid_move(int **board, int move) {
  // If the move is out of bounds, return 0
  if (move / MAX_SIZE >= MAX_SIZE || move % MAX_SIZE >= MAX_SIZE) {
    return 0;
  }

  // If the spot is already taken, return 0
  if (board[move / MAX_SIZE][move % MAX_SIZE] != EMPTY_SPOT) {
    return 0;
  }

  // Otherwise, return 1
  return 1;
}