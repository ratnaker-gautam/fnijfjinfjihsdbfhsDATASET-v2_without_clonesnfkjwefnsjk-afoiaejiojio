//GEMINI-pro DATASET v1.0 Category: Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define BOARD_SIZE 4

// Define the number of mines
#define NUM_MINES 5

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_WON 1
#define GAME_STATE_LOST 2

// Define the board
int board[BOARD_SIZE][BOARD_SIZE];

// Define the number of revealed cells
int num_revealed_cells;

// Define the game state
int game_state;

// Initialize the board
void init_board() {
  // Set all cells to 0
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Place the mines
  srand(time(NULL));
  for (int i = 0; i < NUM_MINES; i++) {
    int x = rand() % BOARD_SIZE;
    int y = rand() % BOARD_SIZE;
    board[x][y] = -1;
  }
}

// Print the board
void print_board() {
  // Print the top border
  printf("    ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  // Print the rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    // Print the row number
    printf("%d: ", i);

    // Print the cells
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == -1) {
        printf("X ");
      } else if (board[i][j] == 0) {
        printf("  ");
      } else {
        printf("%d ", board[i][j]);
      }
    }

    // Print the newline
    printf("\n");
  }
}

// Get a valid input from the user
int get_input(char *prompt, int min, int max) {
  int input;
  do {
    printf("%s: ", prompt);
    scanf("%d", &input);
  } while (input < min || input > max);
  return input;
}

// Reveal a cell
void reveal_cell(int x, int y) {
  // Check if the cell is already revealed
  if (board[x][y] != 0) {
    return;
  }

  // Increment the number of revealed cells
  num_revealed_cells++;

  // Check if the cell is a mine
  if (board[x][y] == -1) {
    // Game over
    game_state = GAME_STATE_LOST;
    return;
  }

  // Check if the cell is adjacent to any mines
  int num_adjacent_mines = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (x + i >= 0 && x + i < BOARD_SIZE && y + j >= 0 && y + j < BOARD_SIZE && board[x + i][y + j] == -1) {
        num_adjacent_mines++;
      }
    }
  }

  // Set the cell value to the number of adjacent mines
  board[x][y] = num_adjacent_mines;

  // If the cell has no adjacent mines, reveal all adjacent cells
  if (num_adjacent_mines == 0) {
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        if (x + i >= 0 && x + i < BOARD_SIZE && y + j >= 0 && y + j < BOARD_SIZE) {
          reveal_cell(x + i, y + j);
        }
      }
    }
  }
}

// Play the game
void play_game() {
  // Initialize the game state
  game_state = GAME_STATE_PLAYING;

  // Initialize the number of revealed cells
  num_revealed_cells = 0;

  // While the game is still playing
  while (game_state == GAME_STATE_PLAYING) {
    // Print the board
    print_board();

    // Get the user input
    int x = get_input("Enter the row number", 0, BOARD_SIZE - 1);
    int y = get_input("Enter the column number", 0, BOARD_SIZE - 1);

    // Reveal the cell
    reveal_cell(x, y);

    // Check if the game is over
    if (game_state == GAME_STATE_LOST) {
      printf("Game over!\n");
    } else if (num_revealed_cells == BOARD_SIZE * BOARD_SIZE - NUM_MINES) {
      game_state = GAME_STATE_WON;
      printf("You win!\n");
    }
  }
}

// Main function
int main() {
  // Initialize the board
  init_board();

  // Play the game
  play_game();

  return 0;
}