//GEMINI-pro DATASET v1.0 Category: Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the player symbols
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game state
#define GAME_IN_PROGRESS 0
#define PLAYER_1_WINS 1
#define PLAYER_2_WINS 2
#define DRAW 3

// Define the game board
char game_board[BOARD_SIZE][BOARD_SIZE];

// Define the current player
char current_player = PLAYER_1;

// Define the game state
int game_state = GAME_IN_PROGRESS;

// Function to print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", game_board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a move is valid
int is_valid_move(int row, int col) {
  return game_board[row][col] == ' ';
}

// Function to make a move
void make_move(int row, int col) {
  game_board[row][col] = current_player;
}

// Function to check if a player has won
int check_win(char player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game_board[i][j] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      if (game_board[i][j] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
    }
  }

  // Check diagonals
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (game_board[i][i] == player) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
  }

  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (game_board[i][BOARD_SIZE - i - 1] == player) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
  }

  // No win yet
  return GAME_IN_PROGRESS;
}

// Function to check if the game is a draw
int check_draw() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game_board[i][j] == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

// Function to get the next move from the player
void get_move(int *row, int *col) {
  printf("Player %c's turn\n", current_player);
  printf("Enter row (0-%d): ", BOARD_SIZE - 1);
  scanf("%d", row);
  printf("Enter column (0-%d): ", BOARD_SIZE - 1);
  scanf("%d", col);
}

// Function to play the game
void play_game() {
  while (game_state == GAME_IN_PROGRESS) {
    // Get the next move from the player
    int row, col;
    get_move(&row, &col);

    // Validate the move
    if (!is_valid_move(row, col)) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    make_move(row, col);

    // Check if the player has won
    game_state = check_win(current_player);

    // If the game is still in progress, switch players
    if (game_state == GAME_IN_PROGRESS) {
      current_player = current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
    }
  }

  // Print the game board
  print_board();

  // Print the game result
  if (game_state == PLAYER_1_WINS) {
    printf("Player 1 wins!\n");
  } else if (game_state == PLAYER_2_WINS) {
    printf("Player 2 wins!\n");
  } else {
    printf("Draw!\n");
  }
}

// Main function
int main() {
  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game_board[i][j] = ' ';
    }
  }

  // Play the game
  play_game();

  return 0;
}