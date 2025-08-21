//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 3

// Define the player symbols
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the empty cell
#define EMPTY_CELL ' '

// Define the winning combinations
int winning_combinations[8][3] = {
  {0, 1, 2},
  {3, 4, 5},
  {6, 7, 8},
  {0, 3, 6},
  {1, 4, 7},
  {2, 5, 8},
  {0, 4, 8},
  {2, 4, 6}
};

// Define the board
char board[BOARD_SIZE * BOARD_SIZE];

// Define the current player
char current_player = PLAYER_X;

// Define the game status
int game_status = 0; // 0 = in progress, 1 = player X wins, 2 = player O wins, 3 = draw

// Function to initialize the board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    board[i] = EMPTY_CELL;
  }
}

// Function to print the board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i * BOARD_SIZE + j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is empty
int is_cell_empty(int cell) {
  return board[cell] == EMPTY_CELL;
}

// Function to make a move
void make_move(int cell) {
  board[cell] = current_player;
}

// Function to check if a player has won
int has_won(char player) {
  for (int i = 0; i < 8; i++) {
    if (board[winning_combinations[i][0]] == player &&
        board[winning_combinations[i][1]] == player &&
        board[winning_combinations[i][2]] == player) {
      return 1;
    }
  }
  return 0;
}

// Function to check if the game is a draw
int is_draw() {
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    if (board[i] == EMPTY_CELL) {
      return 0;
    }
  }
  return 1;
}

// Function to get the best move for the AI
int get_best_move() {
  // Check if the AI can win in the next move
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    if (is_cell_empty(i)) {
      make_move(i);
      if (has_won(PLAYER_O)) {
        return i;
      }
      unmake_move(i);
    }
  }

  // Check if the human player can win in the next move
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    if (is_cell_empty(i)) {
      make_move(i);
      if (has_won(PLAYER_X)) {
        return i;
      }
      unmake_move(i);
    }
  }

  // If the AI cannot win and the human player cannot win, choose a random empty cell
  int empty_cells[BOARD_SIZE * BOARD_SIZE];
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    if (is_cell_empty(i)) {
      empty_cells[num_empty_cells] = i;
      num_empty_cells++;
    }
  }
  int random_index = rand() % num_empty_cells;
  return empty_cells[random_index];
}

// Function to unmake a move
void unmake_move(int cell) {
  board[cell] = EMPTY_CELL;
}

// Function to play the game
void play_game() {
  // Initialize the board
  initialize_board();

  // Print the board
  print_board();

  // While the game is in progress
  while (game_status == 0) {
    // Get the player's move
    int cell;
    if (current_player == PLAYER_X) {
      printf("Enter your move (1-9): ");
      scanf("%d", &cell);
      cell--; // Adjust the cell number to be zero-based
    } else {
      cell = get_best_move();
    }

    // Make the move
    make_move(cell);

    // Print the board
    print_board();

    // Check if the player has won
    if (has_won(current_player)) {
      game_status = current_player == PLAYER_X ? 1 : 2; // Set the game status to the winning player
    } else if (is_draw()) {
      game_status = 3; // Set the game status to a draw
    }

    // Switch the current player
    current_player = current_player == PLAYER_X ? PLAYER_O : PLAYER_X;
  }

  // Print the game status
  if (game_status == 1) {
    printf("Player X wins!\n");
  } else if (game_status == 2) {
    printf("Player O wins!\n");
  } else {
    printf("Draw!\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}