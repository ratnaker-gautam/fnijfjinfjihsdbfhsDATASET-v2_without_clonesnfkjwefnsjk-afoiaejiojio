//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

int board[BOARD_SIZE][BOARD_SIZE];

int check_winner(void) {
  int i, j;

  // Check rows
  for (i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != 0) {
      return board[i][0];
    }
  }

  // Check columns
  for (j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != 0) {
      return board[0][j];
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != 0) {
    return board[0][0];
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != 0) {
    return board[0][2];
  }

  return 0;
}

int minimax(int depth, int maximizing_player) {
  int i, j;
  int best_score;

  // Check if the game is over
  int winner = check_winner();
  if (winner != 0) {
    return winner * (depth + 1);
  }

  // Assign a score to the current board
  int score = 0;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 1) {
        score++;
      } else if (board[i][j] == -1) {
        score--;
      }
    }
  }

  // If this is the maximizing player's turn, we want to find the highest score
  if (maximizing_player) {
    best_score = -10000;
    for (i = 0; i < BOARD_SIZE; i++) {
      for (j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == 0) {
          board[i][j] = 1;
          int score = minimax(depth + 1, 0);
          board[i][j] = 0;
          if (score > best_score) {
            best_score = score;
          }
        }
      }
    }
  } else {
    // If this is the minimizing player's turn, we want to find the lowest score
    best_score = 10000;
    for (i = 0; i < BOARD_SIZE; i++) {
      for (j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == 0) {
          board[i][j] = -1;
          int score = minimax(depth + 1, 1);
          board[i][j] = 0;
          if (score < best_score) {
            best_score = score;
          }
        }
      }
    }
  }

  return best_score;
}

void find_best_move(void) {
  int i, j;
  int best_score;
  int best_move_i;
  int best_move_j;

  best_score = -10000;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        board[i][j] = 1;
        int score = minimax(0, 0);
        board[i][j] = 0;
        if (score > best_score) {
          best_score = score;
          best_move_i = i;
          best_move_j = j;
        }
      }
    }
  }

  board[best_move_i][best_move_j] = 1;
}

int main(void) {
  int i, j;

  // Initialize the board
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Print the initial board
  printf("Initial board:\n");
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  // Loop until the game is over
  while (check_winner() == 0) {
    // Get the player's move
    int move_i, move_j;
    printf("Enter your move (row, column): ");
    scanf("%d %d", &move_i, &move_j);

    // Place the player's move on the board
    board[move_i - 1][move_j - 1] = -1;

    // Find the AI's best move
    find_best_move();

    // Print the updated board
    printf("\nUpdated board:\n");
    for (i = 0; i < BOARD_SIZE; i++) {
      for (j = 0; j < BOARD_SIZE; j++) {
        printf("%d ", board[i][j]);
      }
      printf("\n");
    }
  }

  // Print the winner
  int winner = check_winner();
  if (winner == 1) {
    printf("You win!");
  } else if (winner == -1) {
    printf("The AI wins!");
  } else {
    printf("Tie!");
  }

  return 0;
}