//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the game board size.
#define BOARD_SIZE 8

// Define the player types.
#define PLAYER_ONE 1
#define PLAYER_TWO 2

// Define the cell types.
#define CELL_EMPTY 0
#define CELL_PLAYER_ONE 1
#define CELL_PLAYER_TWO 2

// Define the game state.
#define GAME_STATE_IN_PROGRESS 0
#define GAME_STATE_PLAYER_ONE_WINS 1
#define GAME_STATE_PLAYER_TWO_WINS 2
#define GAME_STATE_TIE 3

// Define the game board.
int board[BOARD_SIZE][BOARD_SIZE];

// Define the current player.
int current_player = PLAYER_ONE;

// Define the game state.
int game_state = GAME_STATE_IN_PROGRESS;

// Define the function to print the game board.
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case CELL_EMPTY:
          printf(" ");
          break;
        case CELL_PLAYER_ONE:
          printf("X");
          break;
        case CELL_PLAYER_TWO:
          printf("O");
          break;
      }
    }
    printf("\n");
  }
}

// Define the function to get the player's move.
void get_player_move(int player) {
  int row, col;

  do {
    printf("Player %d, enter your move (row, col): ", player);
    scanf("%d %d", &row, &col);
  } while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != CELL_EMPTY);

  board[row][col] = (player == PLAYER_ONE) ? CELL_PLAYER_ONE : CELL_PLAYER_TWO;
}

// Define the function to check if the game is over.
int check_game_over() {
  // Check if there is a winner.
  for (int i = 0; i < BOARD_SIZE; i++) {
    // Check the rows.
    if (board[i][0] != CELL_EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return (board[i][0] == CELL_PLAYER_ONE) ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
    }

    // Check the columns.
    if (board[0][i] != CELL_EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return (board[0][i] == CELL_PLAYER_ONE) ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
    }
  }

  // Check the diagonals.
  if (board[0][0] != CELL_EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return (board[0][0] == CELL_PLAYER_ONE) ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
  }

  if (board[0][2] != CELL_EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return (board[0][2] == CELL_PLAYER_ONE) ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
  }

  // Check if there is a tie.
  int empty_cells_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == CELL_EMPTY) {
        empty_cells_count++;
      }
    }
  }

  if (empty_cells_count == 0) {
    return GAME_STATE_TIE;
  }

  // The game is still in progress.
  return GAME_STATE_IN_PROGRESS;
}

// Define the function to play the game.
void play_game() {
  // Print the welcome message.
  printf("Welcome to Tic-Tac-Toe!\n");

  // Initialize the game board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = CELL_EMPTY;
    }
  }

  // Game loop.
  while (game_state == GAME_STATE_IN_PROGRESS) {
    // Print the game board.
    print_board();

    // Get the player's move.
    get_player_move(current_player);

    // Check if the game is over.
    game_state = check_game_over();

    // Switch the current player.
    current_player = (current_player == PLAYER_ONE) ? PLAYER_TWO : PLAYER_ONE;
  }

  // Print the game over message.
  switch (game_state) {
    case GAME_STATE_PLAYER_ONE_WINS:
      printf("Player One wins!\n");
      break;
    case GAME_STATE_PLAYER_TWO_WINS:
      printf("Player Two wins!\n");
      break;
    case GAME_STATE_TIE:
      printf("Tie!\n");
      break;
  }
}

// Define the main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Play the game.
  play_game();

  return 0;
}