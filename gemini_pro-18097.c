//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 8

// Define the player types
#define PLAYER_ONE 1
#define PLAYER_TWO 2

// Define the piece types
#define EMPTY 0
#define BLACK 1
#define WHITE 2
#define KING 3

// Define the move types
#define NORMAL_MOVE 0
#define JUMP_MOVE 1

// Define the game state
#define IN_PROGRESS 0
#define PLAYER_ONE_WINS 1
#define PLAYER_TWO_WINS 2

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Create the player turns
int player_turn = PLAYER_ONE;

// Create the game state
int game_state = IN_PROGRESS;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = EMPTY;
      } else if (i < 3) {
        board[i][j] = BLACK;
      } else if (i > 4) {
        board[i][j] = WHITE;
      }
    }
  }
}

// Function to print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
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

// Function to get the player's move
void get_move(int player) {
  int from_row, from_col, to_row, to_col;

  printf("Player %d, enter your move (from_row from_col to_row to_col): ", player);
  scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

  // Validate the move
  if (!is_valid_move(player, from_row, from_col, to_row, to_col)) {
    printf("Invalid move. Please try again.\n");
    get_move(player);
  }

  // Make the move
  board[to_row][to_col] = board[from_row][from_col];
  board[from_row][from_col] = EMPTY;

  // Check if the player has won
  if (is_winner(player)) {
    game_state = player == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
  }

  // Switch the player turn
  player_turn = player_turn == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
}

// Function to check if a move is valid
int is_valid_move(int player, int from_row, int from_col, int to_row, int to_col) {
  // Check if the from and to squares are valid
  if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
      to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
    return 0;
  }

  // Check if the from square has a piece of the player's color
  if (board[from_row][from_col] != player && board[from_row][from_col] != player + KING) {
    return 0;
  }

  // Check if the to square is empty
  if (board[to_row][to_col] != EMPTY) {
    return 0;
  }

  // Check if the move is a normal move
  if (abs(to_row - from_row) == 1 && abs(to_col - from_col) == 1) {
    return 1;
  }

  // Check if the move is a jump move
  if (abs(to_row - from_row) == 2 && abs(to_col - from_col) == 2) {
    int jumped_row = (from_row + to_row) / 2;
    int jumped_col = (from_col + to_col) / 2;

    if (board[jumped_row][jumped_col] == player + KING) {
      return 0;
    }

    if (board[jumped_row][jumped_col] != player * -1) {
      return 0;
    }

    return 1;
  }

  // The move is not valid
  return 0;
}

// Function to check if a player has won
int is_winner(int player) {
  // Check if the player has any pieces left
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player || board[i][j] == player + KING) {
        return 0;
      }
    }
  }

  // The player has no pieces left, so they have lost
  return 1;
}

// Main function
int main() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // While the game is in progress
  while (game_state == IN_PROGRESS) {
    // Get the player's move
    get_move(player_turn);

    // Print the game board
    print_board();
  }

  // Print the winner
  if (game_state == PLAYER_ONE_WINS) {
    printf("Player One wins!\n");
  } else if (game_state == PLAYER_TWO_WINS) {
    printf("Player Two wins!\n");
  }

  return 0;
}