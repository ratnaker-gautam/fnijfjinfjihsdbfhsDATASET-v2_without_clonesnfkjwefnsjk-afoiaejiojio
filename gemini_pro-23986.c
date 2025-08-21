//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

int board[SIZE][SIZE];

int check_win(int player) {
  int i, j;

  // Check rows
  for (i = 0; i < SIZE; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
      return 1;
    }
  }

  // Check columns
  for (j = 0; j < SIZE; j++) {
    if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  }
  if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  }

  return 0;
}

int minimax(int depth, int player) {
  int i, j;
  int best_score = -2;
  int score;

  // Check if there is a winner
  if (check_win(1)) {
    return -1;
  }
  if (check_win(2)) {
    return 1;
  }

  // If the board is full, it is a draw
  if (depth == 0) {
    return 0;
  }

  // Try all possible moves
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        board[i][j] = player;

        score = -minimax(depth - 1, 3 - player);

        board[i][j] = 0;

        if (score > best_score) {
          best_score = score;
        }
      }
    }
  }

  return best_score;
}

int best_move(int player) {
  int i, j;
  int best_score = -2;
  int best_i = -1;
  int best_j = -1;
  int score;

  // Try all possible moves
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        board[i][j] = player;

        score = -minimax(2, 3 - player);

        board[i][j] = 0;

        if (score > best_score) {
          best_score = score;
          best_i = i;
          best_j = j;
        }
      }
    }
  }

  return best_i * SIZE + best_j;
}

void print_board() {
  int i, j;

  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        printf(" ");
      } else if (board[i][j] == 1) {
        printf("X");
      } else {
        printf("O");
      }
    }
    printf("\n");
  }
}

int main() {
  int player = 1;
  int move;

  // Initialize the board
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Play the game
  while (1) {
    // Print the board
    print_board();

    // Get the player's move
    if (player == 1) {
      printf("Player 1's turn: ");
      scanf("%d", &move);
    } else {
      move = best_move(2);
      printf("Player 2's turn: %d\n", move);
    }

    // Place the player's move on the board
    board[move / SIZE][move % SIZE] = player;

    // Check if there is a winner
    if (check_win(1)) {
      printf("Player 1 wins!\n");
      break;
    }
    if (check_win(2)) {
      printf("Player 2 wins!\n");
      break;
    }

    // Switch to the other player
    player = 3 - player;
  }

  return 0;
}