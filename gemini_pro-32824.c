//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define ROWS 6
#define COLS 7

// Define the player symbols
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game status
#define GAME_IN_PROGRESS 0
#define PLAYER_1_WINS 1
#define PLAYER_2_WINS 2
#define DRAW 3

// Function to print the game board
void print_board(char board[ROWS][COLS]) {
  printf("\n");

  for (int i = ROWS - 1; i >= 0; i--) {
    for (int j = 0; j < COLS; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }

  printf("\n");
}

// Function to get the player's move
int get_move(char board[ROWS][COLS], char player) {
  int column;

  while (1) {
    printf("Player %c, enter your move (1-%d): ", player, COLS);
    scanf("%d", &column);

    if (column < 1 || column > COLS) {
      printf("Invalid move. Please enter a number between 1 and %d.\n", COLS);
    } else if (board[0][column - 1] != ' ') {
      printf("That column is full. Please choose another one.\n");
    } else {
      break;
    }
  }

  return column - 1;
}

// Function to drop a piece into the board
void drop_piece(char board[ROWS][COLS], char player, int column) {
  int row;

  for (row = ROWS - 1; row >= 0; row--) {
    if (board[row][column] == ' ') {
      board[row][column] = player;
      break;
    }
  }
}

// Function to check if the game is over
int check_game_over(char board[ROWS][COLS]) {
  // Check for horizontal wins
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
        return board[i][j] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  // Check for vertical wins
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLS; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
        return board[i][j] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  // Check for diagonal wins
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLS - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
        return board[i][j] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = COLS - 1; j >= 3; j--) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j - 1] && board[i][j] == board[i + 2][j - 2] && board[i][j] == board[i + 3][j - 3]) {
        return board[i][j] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  // Check for a draw
  int num_empty_cells = 0;

  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    return DRAW;
  }

  // The game is still in progress
  return GAME_IN_PROGRESS;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  char board[ROWS][COLS];

  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = ' ';
    }
  }

  // Initialize the game status
  int game_status = GAME_IN_PROGRESS;

  // Initialize the current player
  char current_player = PLAYER_1;

  // Play the game until it is over
  while (game_status == GAME_IN_PROGRESS) {
    // Print the game board
    print_board(board);

    // Get the player's move
    int column = get_move(board, current_player);

    // Drop the piece into the board
    drop_piece(board, current_player, column);

    // Check if the game is over
    game_status = check_game_over(board);

    // Switch to the other player
    current_player = current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
  }

  // Print the game board
  print_board(board);

  // Print the game status
  switch (game_status) {
    case PLAYER_1_WINS:
      printf("Player 1 wins!\n");
      break;
    case PLAYER_2_WINS:
      printf("Player 2 wins!\n");
      break;
    case DRAW:
      printf("Draw!\n");
      break;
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