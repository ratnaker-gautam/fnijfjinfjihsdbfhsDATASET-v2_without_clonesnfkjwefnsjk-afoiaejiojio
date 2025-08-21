//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 6
#define NUM_COLS 7

// Game board
char board[NUM_ROWS][NUM_COLS];

// Player tokens
char player1_token = 'X';
char player2_token = 'O';

// Current player
int current_player = 1;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Function to get the next move from the player
int get_move() {
  int column;
  printf("Player %d, enter a column (1-7): ", current_player);
  scanf("%d", &column);
  return column - 1;
}

// Function to check if the move is valid
int is_valid_move(int column) {
  return column >= 0 && column < NUM_COLS && board[0][column] == ' ';
}

// Function to drop a token into the board
void drop_token(int column) {
  for (int i = NUM_ROWS - 1; i >= 0; i--) {
    if (board[i][column] == ' ') {
      board[i][column] = current_player == 1 ? player1_token : player2_token;
      break;
    }
  }
}

// Function to check if there is a winner
int check_for_winner() {
  // Check for horizontal wins
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
        return current_player;
      }
    }
  }

  // Check for vertical wins
  for (int i = 0; i < NUM_ROWS - 3; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
        return current_player;
      }
    }
  }

  // Check for diagonal wins
  for (int i = 0; i < NUM_ROWS - 3; i++) {
    for (int j = 0; j < NUM_COLS - 3; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
        return current_player;
      }
    }
  }

  for (int i = 0; i < NUM_ROWS - 3; i++) {
    for (int j = 3; j < NUM_COLS; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i + 1][j - 1] && board[i][j] == board[i + 2][j - 2] && board[i][j] == board[i + 3][j - 3]) {
        return current_player;
      }
    }
  }

  // No winner yet
  return 0;
}

// Function to switch players
void switch_players() {
  current_player = current_player == 1 ? 2 : 1;
}

// Main game loop
int main() {
  srand(time(NULL));

  initialize_board();
  print_board();

  int winner = 0;
  while (winner == 0) {
    int column = get_move();
    while (!is_valid_move(column)) {
      printf("Invalid move. Please enter a valid column (1-7): ");
      scanf("%d", &column);
    }
    drop_token(column);
    print_board();
    winner = check_for_winner();
    switch_players();
  }

  if (winner == 1) {
    printf("Player 1 wins!\n");
  } else if (winner == 2) {
    printf("Player 2 wins!\n");
  } else {
    printf("It's a draw!\n");
  }

  return 0;
}