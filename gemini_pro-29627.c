//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Game board dimensions
#define BOARD_WIDTH 7
#define BOARD_HEIGHT 6

// Player types
#define PLAYER_ONE 1
#define PLAYER_TWO 2

// Game state
#define GAME_IN_PROGRESS 0
#define PLAYER_ONE_WINS 1
#define PLAYER_TWO_WINS 2
#define DRAW 3

// Game board
char board[BOARD_HEIGHT][BOARD_WIDTH];

// Current player
int current_player = PLAYER_ONE;

// Game state
int game_state = GAME_IN_PROGRESS;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Function to get the player's move
int get_move() {
  int column;
  printf("Player %d, enter a column (1-7): ", current_player);
  scanf("%d", &column);
  return column - 1;
}

// Function to drop a piece into the board
void drop_piece(int column) {
  for (int i = BOARD_HEIGHT - 1; i >= 0; i--) {
    if (board[i][column] == ' ') {
      board[i][column] = current_player == PLAYER_ONE ? 'X' : 'O';
      break;
    }
  }
}

// Function to check if there is a winner
int check_winner() {
  // Check for horizontal wins
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
        return current_player;
      }
    }
  }

  // Check for vertical wins
  for (int i = 0; i < BOARD_HEIGHT - 3; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
        return current_player;
      }
    }
  }

  // Check for diagonal wins
  for (int i = 0; i < BOARD_HEIGHT - 3; i++) {
    for (int j = 0; j < BOARD_WIDTH - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
        return current_player;
      }
    }
  }

  for (int i = 0; i < BOARD_HEIGHT - 3; i++) {
    for (int j = BOARD_WIDTH - 1; j >= 3; j--) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j - 1] && board[i][j] == board[i + 2][j - 2] && board[i][j] == board[i + 3][j - 3]) {
        return current_player;
      }
    }
  }

  // Check for a draw
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    return DRAW;
  }

  return GAME_IN_PROGRESS;
}

// Main game loop
int main() {
  // Initialize the game board
  initialize_board();

  // Main game loop
  while (game_state == GAME_IN_PROGRESS) {
    // Print the game board
    print_board();

    // Get the player's move
    int column = get_move();

    // Drop the piece into the board
    drop_piece(column);

    // Check if there is a winner
    game_state = check_winner();
  }

  // Print the final game board
  print_board();

  // Print the winner
  if (game_state == PLAYER_ONE_WINS) {
    printf("Player 1 wins!\n");
  } else if (game_state == PLAYER_TWO_WINS) {
    printf("Player 2 wins!\n");
  } else {
    printf("Draw!\n");
  }

  return 0;
}