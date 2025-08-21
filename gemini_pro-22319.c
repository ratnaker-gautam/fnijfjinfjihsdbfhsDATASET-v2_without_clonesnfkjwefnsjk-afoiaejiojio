//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the size of the game board.
#define BOARD_SIZE 10

// Define the number of generations to simulate.
#define GENERATIONS 10

// Define the characters used to represent live and dead cells.
#define LIVE_CELL '*'
#define DEAD_CELL ' '

// Create a function to initialize the game board.
void initialize_board(char board[][BOARD_SIZE]) {
  // Loop through each row and column of the board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Randomly assign each cell to be live or dead.
      board[i][j] = rand() % 2 == 0 ? LIVE_CELL : DEAD_CELL;
    }
  }
}

// Create a function to print the game board.
void print_board(char board[][BOARD_SIZE]) {
  // Loop through each row and column of the board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Print the character representing the cell.
      printf("%c", board[i][j]);
    }
    // Print a newline character at the end of each row.
    printf("\n");
  }
}

// Create a function to count the number of live neighbors for a given cell.
int count_live_neighbors(char board[][BOARD_SIZE], int row, int col) {
  // Initialize the number of live neighbors to 0.
  int live_neighbors = 0;

  // Loop through the 8 cells surrounding the given cell.
  for (int i = row - 1; i <= row + 1; i++) {
    for (int j = col - 1; j <= col + 1; j++) {
      // Check if the cell is within the bounds of the board.
      if (i >= 0 && i < BOARD_SIZE && j >= 0 && j < BOARD_SIZE) {
        // Check if the cell is alive.
        if (board[i][j] == LIVE_CELL) {
          // Increment the number of live neighbors.
          live_neighbors++;
        }
      }
    }
  }

  // Return the number of live neighbors.
  return live_neighbors;
}

// Create a function to update the game board based on the rules of the Game of Life.
void update_board(char board[][BOARD_SIZE]) {
  // Create a temporary board to store the updated values.
  char temp_board[BOARD_SIZE][BOARD_SIZE];

  // Loop through each row and column of the board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Count the number of live neighbors for the current cell.
      int live_neighbors = count_live_neighbors(board, i, j);

      // Apply the rules of the Game of Life to update the cell.
      if (board[i][j] == LIVE_CELL) {
        if (live_neighbors == 2 || live_neighbors == 3) {
          temp_board[i][j] = LIVE_CELL;
        } else {
          temp_board[i][j] = DEAD_CELL;
        }
      } else {
        if (live_neighbors == 3) {
          temp_board[i][j] = LIVE_CELL;
        } else {
          temp_board[i][j] = DEAD_CELL;
        }
      }
    }
  }

  // Copy the temporary board to the original board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = temp_board[i][j];
    }
  }
}

// Create a function to run the Game of Life simulation.
void run_simulation(char board[][BOARD_SIZE]) {
  // Print the initial state of the board.
  print_board(board);

  // Loop through the specified number of generations.
  for (int i = 0; i < GENERATIONS; i++) {
    // Update the board based on the rules of the Game of Life.
    update_board(board);

    // Print the updated state of the board.
    print_board(board);
  }
}

// Create a function to get a random number between two given values.
int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Create a function to create a custom initial state for the game board.
void create_custom_initial_state(char board[][BOARD_SIZE]) {
  // Create a variable to store the number of live cells to place.
  int num_live_cells;

  // Get the number of live cells from the user.
  printf("Enter the number of live cells to place: ");
  scanf("%d", &num_live_cells);

  // Loop through the specified number of live cells.
  for (int i = 0; i < num_live_cells; i++) {
    // Get a random row and column for the live cell.
    int row = get_random_number(0, BOARD_SIZE - 1);
    int col = get_random_number(0, BOARD_SIZE - 1);

    // Place the live cell on the board.
    board[row][col] = LIVE_CELL;
  }
}

// Create the main function.
int main() {
  // Create a game board.
  char board[BOARD_SIZE][BOARD_SIZE];

  // Initialize the game board with a random initial state.
  initialize_board(board);

  // Run the Game of Life simulation.
  run_simulation(board);

  return 0;
}