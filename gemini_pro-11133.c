//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

int board[SIZE][SIZE];

int check_win() {
  int i, j;

  // Check rows
  for (i = 0; i < SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != 0) {
      return board[i][0];
    }
  }

  // Check columns
  for (i = 0; i < SIZE; i++) {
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
  int i, j;
  int best_score = -1000;
  int best_move_i = -1;
  int best_move_j = -1;

  // Check if the game is over
  int winner = check_win();
  if (winner != 0) {
    if (winner == player) {
      return 10;
    } else {
      return -10;
    }
  }

  // Iterate over all possible moves
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      // Check if the cell is empty
      if (board[i][j] == 0) {
        // Place the player's move in the cell
        board[i][j] = player;

        // Recursively call minimax to evaluate the move
        int score = minimax(depth + 1, -player);

        // Undo the move
        board[i][j] = 0;

        // Update the best score and move if necessary
        if (score > best_score) {
          best_score = score;
          best_move_i = i;
          best_move_j = j;
        }
      }
    }
  }

  // Return the best score
  return best_score;
}

int get_best_move(int player) {
  int i, j;
  int best_score = -1000;
  int best_move_i = -1;
  int best_move_j = -1;

  // Iterate over all possible moves
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      // Check if the cell is empty
      if (board[i][j] == 0) {
        // Place the player's move in the cell
        board[i][j] = player;

        // Recursively call minimax to evaluate the move
        int score = minimax(0, -player);

        // Undo the move
        board[i][j] = 0;

        // Update the best score and move if necessary
        if (score > best_score) {
          best_score = score;
          best_move_i = i;
          best_move_j = j;
        }
      }
    }
  }

  // Return the best move
  return best_move_i * SIZE + best_move_j;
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
      if (j < SIZE - 1) {
        printf("|");
      }
    }
    printf("\n");
    if (i < SIZE - 1) {
      printf("---+---+---\n");
    }
  }
}

int main() {
  int player = 1;
  int move;

  while (1) {
    // Print the board
    print_board();

    // Get the player's move
    if (player == 1) {
      printf("Player 1's turn: ");
      scanf("%d", &move);
    } else {
      // AI's turn
      move = get_best_move(player);
      printf("AI's turn: %d\n", move);
    }

    // Place the player's move on the board
    board[move / SIZE][move % SIZE] = player;

    // Check if the game is over
    int winner = check_win();
    if (winner != 0) {
      if (winner == 1) {
        printf("Player 1 wins!\n");
      } else {
        printf("AI wins!\n");
      }
      break;
    }

    // Switch to the other player
    player = -player;
  }

  return 0;
}