//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 8

// Define the player types
#define PLAYER_1 1
#define PLAYER_2 2

// Define the piece types
#define EMPTY 0
#define PIECE_1 1
#define PIECE_2 2
#define KING_1 3
#define KING_2 4

// Define the game state
#define GAME_IN_PROGRESS 0
#define GAME_OVER 1

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Create the player turn
int player_turn = PLAYER_1;

// Create the game state
int game_state = GAME_IN_PROGRESS;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = EMPTY;
      } else {
        if (i < 3) {
          board[i][j] = PIECE_1;
        } else if (i > 4) {
          board[i][j] = PIECE_2;
        } else {
          board[i][j] = EMPTY;
        }
      }
    }
  }
}

// Function to print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf("  ");
          break;
        case PIECE_1:
          printf("P1");
          break;
        case PIECE_2:
          printf("P2");
          break;
        case KING_1:
          printf("K1");
          break;
        case KING_2:
          printf("K2");
          break;
      }
    }
    printf("\n");
  }
}

// Function to get the player's move
void get_player_move(int player) {
  int from_row, from_col, to_row, to_col;

  printf("Player %d, enter your move (from_row, from_col, to_row, to_col): ", player);
  scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

  // Check if the move is valid
  if (is_valid_move(player, from_row, from_col, to_row, to_col)) {
    // Make the move
    make_move(player, from_row, from_col, to_row, to_col);
  } else {
    // Get the player's move again
    get_player_move(player);
  }
}

// Function to check if a move is valid
int is_valid_move(int player, int from_row, int from_col, int to_row, int to_col) {
  // Check if the from and to positions are within the board bounds
  if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
      to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
    return 0;
  }

  // Check if the from position contains a piece of the player's color
  if (board[from_row][from_col] != PIECE_1 && board[from_row][from_col] != PIECE_2 &&
      board[from_row][from_col] != KING_1 && board[from_row][from_col] != KING_2) {
    return 0;
  }

  // Check if the to position is empty
  if (board[to_row][to_col] != EMPTY) {
    return 0;
  }

  // Check if the move is a diagonal move
  if (abs(from_row - to_row) != abs(from_col - to_col)) {
    return 0;
  }

  // Check if the move is a forward move for the player
  if ((player == PLAYER_1 && from_row > to_row) || (player == PLAYER_2 && from_row < to_row)) {
    return 0;
  }

  // Check if the move is a capture move
  if (abs(from_row - to_row) == 2 && abs(from_col - to_col) == 2) {
    int mid_row = (from_row + to_row) / 2;
    int mid_col = (from_col + to_col) / 2;
    if (board[mid_row][mid_col] != EMPTY) {
      return 1;
    } else {
      return 0;
    }
  }

  // The move is valid
  return 1;
}

// Function to make a move
void make_move(int player, int from_row, int from_col, int to_row, int to_col) {
  // Move the piece from the from position to the to position
  board[to_row][to_col] = board[from_row][from_col];
  board[from_row][from_col] = EMPTY;

  // Check if the piece has become a king
  if (player == PLAYER_1 && to_row == 0) {
    board[to_row][to_col] = KING_1;
  } else if (player == PLAYER_2 && to_row == BOARD_SIZE - 1) {
    board[to_row][to_col] = KING_2;
  }

  // Check if the player has won the game
  if (has_player_won(player)) {
    game_state = GAME_OVER;
  } else {
    // Switch the player turn
    player_turn = 3 - player_turn;
  }
}

// Function to check if a player has won the game
int has_player_won(int player) {
  // Check if the player has any pieces left on the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (player == PLAYER_1 && board[i][j] == PIECE_1 || board[i][j] == KING_1) {
        return 0;
      } else if (player == PLAYER_2 && board[i][j] == PIECE_2 || board[i][j] == KING_2) {
        return 0;
      }
    }
  }

  // The player has no pieces left on the board, so they have lost the game
  return 1;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // While the game is in progress
  while (game_state == GAME_IN_PROGRESS) {
    // Get the player's move
    get_player_move(player_turn);

    // Print the game board
    print_board();
  }

  // The game is over, so print the winner
  if (player_turn == PLAYER_1) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }
}

// Main function
int main() {
  // Play the game
  play_game();

  return 0;
}