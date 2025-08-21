//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define RED 'R'
#define BLACK 'B'
#define EMPTY ' '

// Board representation
char board[BOARD_SIZE][BOARD_SIZE];

// Player turn
char player_turn = RED;

// Function to initialize the board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          board[i][j] = BLACK;
        } else if (i > 4) {
          board[i][j] = RED;
        } else {
          board[i][j] = EMPTY;
        }
      } else {
        board[i][j] = EMPTY;
      }
    }
  }
}

// Function to print the board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a move is valid
int is_valid_move(int from_row, int from_col, int to_row, int to_col) {
  // Check if the starting position is valid
  if (board[from_row][from_col] == EMPTY) {
    return 0;
  }

  // Check if the starting and ending positions are on the same diagonal
  if (abs(from_row - to_row) != abs(from_col - to_col)) {
    return 0;
  }

  // Check if the move is forward
  if (player_turn == RED && from_row >= to_row) {
    return 0;
  } else if (player_turn == BLACK && from_row <= to_row) {
    return 0;
  }

  // Check if the move is a capture
  if (abs(from_row - to_row) == 2 && abs(from_col - to_col) == 2) {
    int middle_row = (from_row + to_row) / 2;
    int middle_col = (from_col + to_col) / 2;

    if (board[middle_row][middle_col] != player_turn) {
      return 1;
    }
  }

  // Check if the move is a normal move
  if (abs(from_row - to_row) == 1 && abs(from_col - to_col) == 1) {
    return 1;
  }

  return 0;
}

// Function to make a move
void make_move(int from_row, int from_col, int to_row, int to_col) {
  // Move the piece
  board[to_row][to_col] = board[from_row][from_col];
  board[from_row][from_col] = EMPTY;

  // Check if the piece became a king
  if (player_turn == RED && to_row == 0) {
    board[to_row][to_col] = 'r';
  } else if (player_turn == BLACK && to_row == BOARD_SIZE - 1) {
    board[to_row][to_col] = 'b';
  }

  // Check if a capture was made
  if (abs(from_row - to_row) == 2 && abs(from_col - to_col) == 2) {
    int middle_row = (from_row + to_row) / 2;
    int middle_col = (from_col + to_col) / 2;

    board[middle_row][middle_col] = EMPTY;
  }

  // Switch the player turn
  player_turn = player_turn == RED ? BLACK : RED;
}

// Function to get the player's input
void get_player_input(int *from_row, int *from_col, int *to_row, int *to_col) {
  char input[100];

  printf("Enter your move (e.g. 0,0 2,2): ");
  gets(input);

  sscanf(input, "%d,%d %d,%d", from_row, from_col, to_row, to_col);
}

// Function to determine the winner
char get_winner() {
  // Check if Red has any pieces left
  int red_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == RED || board[i][j] == 'r') {
        red_count++;
      }
    }
  }

  if (red_count == 0) {
    return BLACK;
  }

  // Check if Black has any pieces left
  int black_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == BLACK || board[i][j] == 'b') {
        black_count++;
      }
    }
  }

  if (black_count == 0) {
    return RED;
  }

  // No winner yet
  return EMPTY;
}

int main() {
  // Initialize the board
  initialize_board();

  // Print the board
  print_board();

  // Loop until a winner is determined
  while (get_winner() == EMPTY) {
    // Get the player's input
    int from_row, from_col, to_row, to_col;
    get_player_input(&from_row, &from_col, &to_row, &to_col);

    // Check if the move is valid
    if (is_valid_move(from_row, from_col, to_row, to_col)) {
      // Make the move
      make_move(from_row, from_col, to_row, to_col);
      
      // Print the board
      print_board();
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }

  // Announce the winner
  char winner = get_winner();
  if (winner == RED) {
    printf("Red wins!\n");
  } else if (winner == BLACK) {
    printf("Black wins!\n");
  }

  return 0;
}