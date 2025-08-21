//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// Define the game states
#define GAME_NOT_STARTED 0
#define GAME_IN_PROGRESS 1
#define GAME_OVER 2

// Define the error codes
#define ERROR_INVALID_MOVE -1
#define ERROR_INVALID_PIECE -2
#define ERROR_INVALID_POSITION -3
#define ERROR_GAME_NOT_STARTED -4
#define ERROR_GAME_OVER -5

// Define the board
char board[BOARD_SIZE][BOARD_SIZE];

// Define the current player
int current_player;

// Define the game state
int game_state;

// Initialize the board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = EMPTY;
      } else if (i < 3) {
        board[i][j] = BLACK;
      } else if (i > 4) {
        board[i][j] = WHITE;
      } else {
        board[i][j] = EMPTY;
      }
    }
  }
}

// Print the board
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

// Get the player type at a given position
int get_player_type(int x, int y) {
  if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
    return ERROR_INVALID_POSITION;
  }
  return board[x][y];
}

// Make a move
int make_move(int x1, int y1, int x2, int y2) {
  if (game_state != GAME_IN_PROGRESS) {
    return ERROR_GAME_NOT_STARTED;
  }
  if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
      x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
    return ERROR_INVALID_POSITION;
  }
  if (board[x1][y1] == EMPTY) {
    return ERROR_INVALID_PIECE;
  }
  if (board[x1][y1] == BLACK && current_player != PLAYER_ONE) {
    return ERROR_INVALID_MOVE;
  }
  if (board[x1][y1] == WHITE && current_player != PLAYER_TWO) {
    return ERROR_INVALID_MOVE;
  }
  int move_type = NORMAL_MOVE;
  if (abs(x2 - x1) == 2 && abs(y2 - y1) == 2) {
    move_type = JUMP_MOVE;
  }
  if (move_type == NORMAL_MOVE) {
    if (abs(x2 - x1) != 1 || abs(y2 - y1) != 1) {
      return ERROR_INVALID_MOVE;
    }
    board[x2][y2] = board[x1][y1];
    board[x1][y1] = EMPTY;
  } else if (move_type == JUMP_MOVE) {
    if (abs(x2 - x1) != 2 || abs(y2 - y1) != 2) {
      return ERROR_INVALID_MOVE;
    }
    int x3 = (x1 + x2) / 2;
    int y3 = (y1 + y2) / 2;
    if (board[x3][y3] == EMPTY) {
      return ERROR_INVALID_MOVE;
    }
    board[x2][y2] = board[x1][y1];
    board[x1][y1] = EMPTY;
    board[x3][y3] = EMPTY;
  }
  if (current_player == PLAYER_ONE && y2 == 0) {
    board[x2][y2] = KING;
  } else if (current_player == PLAYER_TWO && y2 == 7) {
    board[x2][y2] = KING;
  }
  current_player = (current_player == PLAYER_ONE) ? PLAYER_TWO : PLAYER_ONE;
  return 0;
}

// Check for a winner
int check_winner() {
  if (game_state != GAME_IN_PROGRESS) {
    return ERROR_GAME_NOT_STARTED;
  }
  int black_count = 0;
  int white_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == BLACK) {
        black_count++;
      } else if (board[i][j] == WHITE) {
        white_count++;
      }
    }
  }
  if (black_count == 0) {
    return PLAYER_TWO;
  } else if (white_count == 0) {
    return PLAYER_ONE;
  } else {
    return 0;
  }
}

// Main game loop
int main() {
  // Initialize the board
  init_board();

  // Set the current player
  current_player = PLAYER_ONE;

  // Set the game state
  game_state = GAME_IN_PROGRESS;

  // Print the board
  print_board();

  // Main game loop
  while (game_state == GAME_IN_PROGRESS) {
    // Get the player's move
    int x1, y1, x2, y2;
    printf("Player %d, enter your move: ", current_player);
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    // Make the move
    int error_code = make_move(x1 - 1, y1 - 1, x2 - 1, y2 - 1);

    // Check for errors
    if (error_code != 0) {
      switch (error_code) {
        case ERROR_INVALID_MOVE:
          printf("Invalid move\n");
          break;
        case ERROR_INVALID_PIECE:
          printf("Invalid piece\n");
          break;
        case ERROR_INVALID_POSITION:
          printf("Invalid position\n");
          break;
        case ERROR_GAME_NOT_STARTED:
          printf("Game not started\n");
          break;
        case ERROR_GAME_OVER:
          printf("Game over\n");
          break;
      }
    } else {
      // Print the board
      print_board();

      // Check for a winner
      int winner = check_winner();
      if (winner != 0) {
        printf("Player %d wins!\n", winner);
        game_state = GAME_OVER;
      }
    }
  }

  return 0;
}