//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

int board[BOARD_SIZE][BOARD_SIZE];

void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case 0:
          printf(" ");
          break;
        case 1:
          printf("X");
          break;
        case 2:
          printf("O");
          break;
      }
    }
    printf("\n");
  }
}

int check_win() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != 0) {
      return board[i][0];
    }
  }

  // Check columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != 0) {
      return board[0][i];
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

int minimax(int depth, int player) {
  // Check if the game is over
  int winner = check_win();
  if (winner != 0) {
    return winner * (depth + 1);
  }

  // Get all possible moves for the current player
  int best_score = player == 1 ? -10000 : 10000;
  int best_move_i = -1;
  int best_move_j = -1;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        board[i][j] = player;
        int score = minimax(depth + 1, -player);
        board[i][j] = 0;
        if (player == 1) {
          if (score > best_score) {
            best_score = score;
            best_move_i = i;
            best_move_j = j;
          }
        } else {
          if (score < best_score) {
            best_score = score;
            best_move_i = i;
            best_move_j = j;
          }
        }
      }
    }
  }

  if (depth == 0) {
    board[best_move_i][best_move_j] = player;
  }

  return best_score;
}

int main() {
  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Print the initial board
  print_board();

  // Get the player's move
  int player = 1;
  while (1) {
    if (player == 1) {
      printf("Human's turn (1): ");
      int i, j;
      scanf("%d %d", &i, &j);
      board[i][j] = player;
    } else {
      printf("AI's turn (2): ");
      int i, j;
      minimax(0, player);
      printf("%d %d\n", i, j);
      board[i][j] = player;
    }

    // Check if the game is over
    int winner = check_win();
    if (winner != 0) {
      print_board();
      if (winner == 1) {
        printf("Human wins!\n");
      } else if (winner == 2) {
        printf("AI wins!\n");
      } else {
        printf("It's a draw!\n");
      }
      break;
    }

    // Print the updated board
    print_board();

    // Switch the player
    player = -player;
  }

  return 0;
}