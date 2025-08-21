//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player pieces
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game state
#define GAME_IN_PROGRESS 0
#define PLAYER1_WIN 1
#define PLAYER2_WIN 2
#define DRAW 3

// Function to initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to check if a move is valid
int is_valid_move(int x, int y) {
  return (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && board[x][y] == ' ');
}

// Function to make a move
void make_move(int x, int y, char player) {
  board[x][y] = player;
}

// Function to check if a player has won
int has_won(char player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      if (board[i][j] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0, j = 0; i < BOARD_SIZE && j < BOARD_SIZE; i++, j++) {
    if (board[i][j] == player) {
      count1++;
    }
  }
  if (count1 == BOARD_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0, j = BOARD_SIZE - 1; i < BOARD_SIZE && j >= 0; i++, j--) {
    if (board[i][j] == player) {
      count2++;
    }
  }
  if (count2 == BOARD_SIZE) {
    return 1;
  }

  return 0;
}

// Function to check if the game is a draw
int is_draw() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

// Function to get the next player
char get_next_player(char current_player) {
  return (current_player == PLAYER1) ? PLAYER2 : PLAYER1;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Get the first player
  char current_player = PLAYER1;

  // Play the game until someone wins or it's a draw
  while (1) {
    // Get the player's move
    int x, y;
    printf("Player %c, enter your move (x, y): ", current_player);
    scanf("%d %d", &x, &y);

    // Check if the move is valid
    if (!is_valid_move(x, y)) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    make_move(x, y, current_player);

    // Print the game board
    print_board();

    // Check if the player has won
    if (has_won(current_player)) {
      printf("Player %c wins!\n", current_player);
      break;
    }

    // Check if the game is a draw
    if (is_draw()) {
      printf("Draw!\n");
      break;
    }

    // Get the next player
    current_player = get_next_player(current_player);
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