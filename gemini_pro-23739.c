//GEMINI-pro DATASET v1.0 Category: Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 4

// Define the possible game states
#define GAME_STATE_PLAYING 0
#define GAME_STATE_WON 1
#define GAME_STATE_LOST 2

// Define the possible directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Create a new game board
int board[BOARD_SIZE][BOARD_SIZE];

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
int is_won() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 2048) {
        return 1;
      }
    }
  }
  return 0;
}

// Check if the game is lost
int is_lost() {
  // Check if there are any empty cells
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }

  // Check if there are any possible moves
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i > 0 && board[i][j] == board[i - 1][j]) {
        return 0;
      }
      if (j > 0 && board[i][j] == board[i][j - 1]) {
        return 0;
      }
      if (i < BOARD_SIZE - 1 && board[i][j] == board[i + 1][j]) {
        return 0;
      }
      if (j < BOARD_SIZE - 1 && board[i][j] == board[i][j + 1]) {
        return 0;
      }
    }
  }

  return 1;
}

// Get a random number between 0 and 2
int get_random_number() {
  return rand() % 3;
}

// Add a new tile to the game board
void add_tile() {
  int i, j;

  // Get a random empty cell
  do {
    i = get_random_number();
    j = get_random_number();
  } while (board[i][j] != 0);

  // Add a new tile with a value of 2 or 4
  board[i][j] = get_random_number() == 0 ? 2 : 4;
}

// Move the tiles in the given direction
void move_tiles(int direction) {
  switch (direction) {
    case UP:
      for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 1; j < BOARD_SIZE; j++) {
          if (board[j][i] != 0) {
            int k = j - 1;
            while (k >= 0 && board[k][i] == 0) {
              k--;
            }
            if (k >= 0 && board[k][i] == board[j][i]) {
              board[k][i] *= 2;
              board[j][i] = 0;
            } else if (k + 1 != j) {
              board[k + 1][i] = board[j][i];
              board[j][i] = 0;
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
            if (k < BOARD_SIZE && board[i][k] == board[i][j]) {
              board[i][k] *= 2;
              board[i][j] = 0;
            } else if (k - 1 != j) {
              board[i][k - 1] = board[i][j];
              board[i][j] = 0;
            }
          }
        }
      }
      break;
    case DOWN:
      for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = BOARD_SIZE - 2; j >= 0; j--) {
          if (board[j][i] != 0) {
            int k = j + 1;
            while (k < BOARD_SIZE && board[k][i] == 0) {
              k++;
            }
            if (k < BOARD_SIZE && board[k][i] == board[j][i]) {
              board[k][i] *= 2;
              board[j][i] = 0;
            } else if (k - 1 != j) {
              board[k - 1][i] = board[j][i];
              board[j][i] = 0;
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
            if (k >= 0 && board[i][k] == board[i][j]) {
              board[i][k] *= 2;
              board[i][j] = 0;
            } else if (k + 1 != j) {
              board[i][k + 1] = board[i][j];
              board[i][j] = 0;
            }
          }
        }
      }
      break;
  }
}

// Get the user input
int get_user_input() {
  int direction;

  printf("Enter a direction (0: up, 1: right, 2: down, 3: left): ");
  scanf("%d", &direction);

  return direction;
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Add two random tiles to the game board
  add_tile();
  add_tile();

  // Game loop
  while (1) {
    // Print the game board
    print_board();

    // Get the user input
    int direction = get_user_input();

    // Move the tiles in the given direction
    move_tiles(direction);

    // Add a new tile to the game board
    add_tile();

    // Check if the game is won or lost
    int game_state = is_won() ? GAME_STATE_WON : is_lost() ? GAME_STATE_LOST : GAME_STATE_PLAYING;

    // Print the game state
    switch (game_state) {
      case GAME_STATE_WON:
        printf("You win!\n");
        break;
      case GAME_STATE_LOST:
        printf("You lose!\n");
        break;
      case GAME_STATE_PLAYING:
        printf("Keep playing!\n");
        break;
    }

    // Exit the game if it is won or lost
    if (game_state != GAME_STATE_PLAYING) {
      break;
    }
  }

  return 0;
}