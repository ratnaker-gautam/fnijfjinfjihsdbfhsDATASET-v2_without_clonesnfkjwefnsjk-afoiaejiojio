//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the board
#define BOARD_SIZE 8

// Define the different types of pieces
#define EMPTY 0
#define BLACK 1
#define WHITE 2
#define KING 3

// Define the different directions that a piece can move
#define UP_LEFT -9
#define UP_RIGHT -7
#define DOWN_LEFT 7
#define DOWN_RIGHT 9

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Create a function to print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf("  ");
          break;
        case BLACK:
          printf("B ");
          break;
        case WHITE:
          printf("W ");
          break;
        case KING:
          printf("K ");
          break;
      }
    }
    printf("\n");
  }
}

// Create a function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          board[i][j] = BLACK;
        } else if (i > 4) {
          board[i][j] = WHITE;
        } else {
          board[i][j] = EMPTY;
        }
      } else {
        board[i][j] = EMPTY;
      }
    }
  }
}

// Create a function to check if a move is valid
bool is_valid_move(int from_row, int from_col, int to_row, int to_col) {
  // Check if the from and to squares are on the board
  if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE || to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
    return false;
  }

  // Check if the from square is empty
  if (board[from_row][from_col] == EMPTY) {
    return false;
  }

  // Check if the to square is empty
  if (board[to_row][to_col] != EMPTY) {
    return false;
  }

  // Check if the piece is moving in the correct direction
  int direction = to_row - from_row;
  if (board[from_row][from_col] == BLACK) {
    if (direction != UP_LEFT && direction != UP_RIGHT) {
      return false;
    }
  } else if (board[from_row][from_col] == WHITE) {
    if (direction != DOWN_LEFT && direction != DOWN_RIGHT) {
      return false;
    }
  }

  // Check if the piece is jumping over an opponent's piece
  if (abs(direction) == 2) {
    int jump_row = (from_row + to_row) / 2;
    int jump_col = (from_col + to_col) / 2;
    if (board[jump_row][jump_col] == EMPTY) {
      return false;
    }
  }

  // If all of the checks pass, then the move is valid
  return true;
}

// Create a function to make a move
void make_move(int from_row, int from_col, int to_row, int to_col) {
  // Check if the move is valid
  if (!is_valid_move(from_row, from_col, to_row, to_col)) {
    return;
  }

  // Move the piece
  board[to_row][to_col] = board[from_row][from_col];
  board[from_row][from_col] = EMPTY;

  // Check if the piece has become a king
  if (board[to_row][to_col] == BLACK && to_row == 0) {
    board[to_row][to_col] = KING;
  } else if (board[to_row][to_col] == WHITE && to_row == BOARD_SIZE - 1) {
    board[to_row][to_col] = KING;
  }

  // Check if the opponent has any valid moves
  bool has_valid_moves = false;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == BLACK || board[i][j] == WHITE) {
        for (int k = 0; k < BOARD_SIZE; k++) {
          for (int l = 0; l < BOARD_SIZE; l++) {
            if (is_valid_move(i, j, k, l)) {
              has_valid_moves = true;
            }
          }
        }
      }
    }
  }

  // If the opponent has no valid moves, then the game is over
  if (!has_valid_moves) {
    printf("Game over! %s wins!\n", board[from_row][from_col] == BLACK ? "Black" : "White");
    exit(0);
  }
}

// Create a function to get the player's move
void get_player_move(int *from_row, int *from_col, int *to_row, int *to_col) {
  printf("Enter the row and column of the piece you want to move (e.g. 0 0): ");
  scanf("%d %d", from_row, from_col);

  printf("Enter the row and column of the square you want to move to (e.g. 2 2): ");
  scanf("%d %d", to_row, to_col);
}

// Create a function to play the game
void play_game() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // Get the player's move
  int from_row, from_col, to_row, to_col;
  get_player_move(&from_row, &from_col, &to_row, &to_col);

  // Make the move
  make_move(from_row, from_col, to_row, to_col);

  // Print the game board
  print_board();
}

// Main function
int main() {
  // Play the game
  play_game();

  return 0;
}