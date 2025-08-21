//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 4
int board[BOARD_SIZE][BOARD_SIZE];

// Define the possible moves
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Define the game state
#define PLAYING 0
#define WON 1
#define LOST 2

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if the game is won
int check_win() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 2048) {
        return WON;
      }
    }
  }
  return PLAYING;
}

// Check if the game is lost
int check_lose() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        return PLAYING;
      }
    }
  }
  return LOST;
}

// Get a random number
int get_random_number() {
  return rand() % 4;
}

// Add a new tile to the board
void add_tile() {
  int i, j;
  do {
    i = get_random_number();
    j = get_random_number();
  } while (board[i][j] != 0);
  board[i][j] = 2;
}

// Merge two tiles
void merge_tiles(int i, int j, int direction) {
  if (board[i][j] == board[i + direction][j] && board[i][j] != 0) {
    board[i][j] *= 2;
    board[i + direction][j] = 0;
  }
}

// Move the tiles in the given direction
void move_tiles(int direction) {
  switch (direction) {
    case UP:
      for (int i = 1; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
          if (board[i][j] != 0) {
            int k = i - 1;
            while (k >= 0 && board[k][j] == 0) {
              k--;
            }
            if (k >= 0) {
              merge_tiles(k, j, direction);
              board[k + 1][j] = board[i][j];
              board[i][j] = 0;
            }
          }
        }
      }
      break;
    case DOWN:
      for (int i = BOARD_SIZE - 2; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
          if (board[i][j] != 0) {
            int k = i + 1;
            while (k < BOARD_SIZE && board[k][j] == 0) {
              k++;
            }
            if (k < BOARD_SIZE) {
              merge_tiles(k, j, direction);
              board[k - 1][j] = board[i][j];
              board[i][j] = 0;
            }
          }
        }
      }
      break;
    case LEFT:
      for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 1; j < BOARD_SIZE; j++) {
          if (board[i][j] != 0) {
            int k = j - 1;
            while (k >= 0 && board[i][k] == 0) {
              k--;
            }
            if (k >= 0) {
              merge_tiles(i, k, direction);
              board[i][k + 1] = board[i][j];
              board[i][j] = 0;
            }
          }
        }
      }
      break;
    case RIGHT:
      for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = BOARD_SIZE - 2; j >= 0; j--) {
          if (board[i][j] != 0) {
            int k = j + 1;
            while (k < BOARD_SIZE && board[i][k] == 0) {
              k++;
            }
            if (k < BOARD_SIZE) {
              merge_tiles(i, k, direction);
              board[i][k - 1] = board[i][j];
              board[i][j] = 0;
            }
          }
        }
      }
      break;
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Add two tiles to the board
  add_tile();
  add_tile();

  // Print the game board
  printf("2048\n");
  print_board();

  // Main game loop
  while (1) {
    // Get the user's input
    char input;
    scanf(" %c", &input);

    // Move the tiles in the given direction
    switch (input) {
      case 'w':
        move_tiles(UP);
        break;
      case 's':
        move_tiles(DOWN);
        break;
      case 'a':
        move_tiles(LEFT);
        break;
      case 'd':
        move_tiles(RIGHT);
        break;
      case 'q':
        return 0;
    }

    // Add a new tile to the board
    add_tile();

    // Print the game board
    print_board();

    // Check if the game is won or lost
    int game_state = check_win();
    if (game_state == WON) {
      printf("You win!\n");
      return 0;
    } else if (game_state == LOST) {
      printf("You lose!\n");
      return 0;
    }
  }

  return 0;
}