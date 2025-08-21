//GEMINI-pro DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define BOARD_SIZE 8

// Define the number of mines
#define NUM_MINES 10

// Define the mine character
#define MINE_CHAR '*'

// Define the empty cell character
#define EMPTY_CELL_CHAR ' '

// Define the flag character
#define FLAG_CHAR 'F'

// Define the game states
#define STATE_PLAYING 0
#define STATE_WIN 1
#define STATE_LOSE 2

// Create the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Create the mine locations array
int mine_locations[NUM_MINES][2];

// Create the game state variable
int game_state = STATE_PLAYING;

// Create the number of mines remaining variable
int num_mines_remaining = NUM_MINES;

// Create the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CELL_CHAR;
    }
  }

  // Place the mines
  for (int i = 0; i < NUM_MINES; i++) {
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;

    while (board[row][col] == MINE_CHAR) {
      row = rand() % BOARD_SIZE;
      col = rand() % BOARD_SIZE;
    }

    board[row][col] = MINE_CHAR;
    mine_locations[i][0] = row;
    mine_locations[i][1] = col;
  }

  // Print the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }

  // Get the player's input
  while (game_state == STATE_PLAYING) {
    int row, col, action;

    printf("Enter row: ");
    scanf("%d", &row);

    printf("Enter col: ");
    scanf("%d", &col);

    printf("Enter action (0: reveal, 1: flag): ");
    scanf("%d", &action);

    // Reveal the cell
    if (action == 0) {
      if (board[row][col] == MINE_CHAR) {
        game_state = STATE_LOSE;
      } else {
        int num_mines_adjacent = count_mines_adjacent(row, col);
        board[row][col] = '0' + num_mines_adjacent;

        if (num_mines_adjacent == 0) {
          reveal_adjacent_cells(row, col);
        }
      }
    }
    // Flag the cell
    else if (action == 1) {
      if (board[row][col] == FLAG_CHAR) {
        board[row][col] = EMPTY_CELL_CHAR;
        num_mines_remaining++;
      } else {
        board[row][col] = FLAG_CHAR;
        num_mines_remaining--;
      }
    }

    // Check if the player has won
    if (num_mines_remaining == 0) {
      game_state = STATE_WIN;
    }

    // Print the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        printf("%c ", board[i][j]);
      }
      printf("\n");
    }
  }

  // Print the game over message
  if (game_state == STATE_WIN) {
    printf("You win!\n");
  } else if (game_state == STATE_LOSE) {
    printf("You lose!\n");
  }

  return 0;
}

// Count the number of mines adjacent to a cell
int count_mines_adjacent(int row, int col) {
  int num_mines_adjacent = 0;

  for (int i = row - 1; i <= row + 1; i++) {
    for (int j = col - 1; j <= col + 1; j++) {
      if (i >= 0 && i < BOARD_SIZE && j >= 0 && j < BOARD_SIZE && board[i][j] == MINE_CHAR) {
        num_mines_adjacent++;
      }
    }
  }

  return num_mines_adjacent;
}

// Reveal the adjacent cells to a cell
void reveal_adjacent_cells(int row, int col) {
  for (int i = row - 1; i <= row + 1; i++) {
    for (int j = col - 1; j <= col + 1; j++) {
      if (i >= 0 && i < BOARD_SIZE && j >= 0 && j < BOARD_SIZE && board[i][j] == EMPTY_CELL_CHAR) {
        int num_mines_adjacent = count_mines_adjacent(i, j);
        board[i][j] = '0' + num_mines_adjacent;

        if (num_mines_adjacent == 0) {
          reveal_adjacent_cells(i, j);
        }
      }
    }
  }
}