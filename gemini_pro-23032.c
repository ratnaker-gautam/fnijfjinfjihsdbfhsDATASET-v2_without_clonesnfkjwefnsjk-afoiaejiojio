//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

// Board size
#define SIZE 8

// Player types
#define PLAYER1 1
#define PLAYER2 2

// Board state
int board[SIZE][SIZE];

// Function to initialize the board
void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = 0; // Empty square
      } else if (i < 3) {
        board[i][j] = PLAYER1; // Player 1's piece
      } else if (i > 4) {
        board[i][j] = PLAYER2; // Player 2's piece
      } else {
        board[i][j] = 0; // Empty square
      }
    }
  }
}

// Function to print the board
void print_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        printf("  "); // Empty square
      } else if (board[i][j] == PLAYER1) {
        printf("P1"); // Player 1's piece
      } else if (board[i][j] == PLAYER2) {
        printf("P2"); // Player 2's piece
      }
    }
    printf("\n");
  }
}

// Function to get the player's move
int get_move(int player) {
  int move;
  printf("Player %d's turn: ", player);
  scanf("%d", &move);
  return move;
}

// Function to check if the move is valid
int is_valid_move(int player, int move) {
  if (move < 1 || move > 64) {
    return 0; // Move is out of bounds
  }

  int row = (move - 1) / 8;
  int col = (move - 1) % 8;

  if (board[row][col] != 0) {
    return 0; // Square is not empty
  }

  if (player == PLAYER1) {
    if (row == 0 || board[row - 1][col] != PLAYER2) {
      return 0; // Player 1 can only move forward and capture player 2's pieces
    }
  } else if (player == PLAYER2) {
    if (row == 7 || board[row + 1][col] != PLAYER1) {
      return 0; // Player 2 can only move forward and capture player 1's pieces
    }
  }

  return 1; // Move is valid
}

// Function to make the move
void make_move(int player, int move) {
  int row = (move - 1) / 8;
  int col = (move - 1) % 8;

  board[row][col] = player;

  if (player == PLAYER1) {
    if (row == 0) {
      board[row][col] = PLAYER1 | 1; // Promote to king
    }
  } else if (player == PLAYER2) {
    if (row == 7) {
      board[row][col] = PLAYER2 | 1; // Promote to king
    }
  }
}

// Function to check if the game is over
int is_game_over() {
  int player1_pieces = 0;
  int player2_pieces = 0;

  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == PLAYER1) {
        player1_pieces++;
      } else if (board[i][j] == PLAYER2) {
        player2_pieces++;
      }
    }
  }

  if (player1_pieces == 0) {
    return PLAYER2; // Player 2 wins
  } else if (player2_pieces == 0) {
    return PLAYER1; // Player 1 wins
  } else {
    return 0; // Game is not over
  }
}

int main() {
  init_board();
  print_board();

  int player = PLAYER1;
  int move;

  while ((move = get_move(player)) != 64) {
    if (is_valid_move(player, move)) {
      make_move(player, move);
      print_board();

      if (is_game_over()) {
        printf("Player %d wins!\n", is_game_over());
        break;
      }

      player = player == PLAYER1 ? PLAYER2 : PLAYER1;
    } else {
      printf("Invalid move. Try again.\n");
    }
  }

  return 0;
}