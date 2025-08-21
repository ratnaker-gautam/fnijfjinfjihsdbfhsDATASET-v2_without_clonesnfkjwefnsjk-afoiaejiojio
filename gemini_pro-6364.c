//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];

void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case PLAYER_X:
          printf("X");
          break;
        case PLAYER_O:
          printf("O");
          break;
        case EMPTY:
          printf(" ");
          break;
      }
    }
    printf("\n");
  }
}

int check_winner() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0];
    }
  }

  // Check columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i];
    }
  }

  // Check diagonals
  if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }
  if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2];
  }

  return EMPTY;
}

int minimax(int depth, int player) {
  // Check if someone has already won
  int winner = check_winner();
  if (winner == PLAYER_X) {
    return -1;
  } else if (winner == PLAYER_O) {
    return 1;
  } else if (winner == EMPTY) {
    return 0;
  }

  // Recursively explore all possible moves and find the best one
  int best_score;
  if (player == PLAYER_X) {
    best_score = -10000;
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == EMPTY) {
          board[i][j] = PLAYER_X;
          int score = minimax(depth + 1, PLAYER_O);
          board[i][j] = EMPTY;
          if (score > best_score) {
            best_score = score;
          }
        }
      }
    }
  } else {
    best_score = 10000;
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == EMPTY) {
          board[i][j] = PLAYER_O;
          int score = minimax(depth + 1, PLAYER_X);
          board[i][j] = EMPTY;
          if (score < best_score) {
            best_score = score;
          }
        }
      }
    }
  }

  return best_score;
}

int best_move(int player) {
  // Find the best move using minimax
  int best_i = -1;
  int best_j = -1;
  int best_score = -10000;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        board[i][j] = player;
        int score = minimax(0, player == PLAYER_X ? PLAYER_O : PLAYER_X);
        board[i][j] = EMPTY;
        if (score > best_score) {
          best_score = score;
          best_i = i;
          best_j = j;
        }
      }
    }
  }

  return best_i * BOARD_SIZE + best_j;
}

int main() {
  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Print the initial game board
  print_board();

  // Loop until someone wins or the game ends in a draw
  int winner = EMPTY;
  while (winner == EMPTY) {
    // Get the player's move
    int move;
    printf("Enter your move (1-9): ");
    scanf("%d", &move);
    move--;

    // Check if the player's move is valid
    if (move < 0 || move >= BOARD_SIZE * BOARD_SIZE || board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY) {
      printf("Invalid move\n");
      continue;
    }

    // Place the player's move on the board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_X;

    // Print the game board
    print_board();

    // Check if the player has won
    winner = check_winner();
    if (winner == PLAYER_X) {
      printf("You win!\n");
      break;
    }

    // Get the computer's move
    move = best_move(PLAYER_O);

    // Place the computer's move on the board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_O;

    // Print the game board
    print_board();

    // Check if the computer has won
    winner = check_winner();
    if (winner == PLAYER_O) {
      printf("Computer wins!\n");
      break;
    }
  }

  // Check if the game ended in a draw
  if (winner == EMPTY) {
    printf("Draw!\n");
  }

  return 0;
}