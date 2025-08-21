//GEMINI-pro DATASET v1.0 Category: Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 8

// Define the player symbols
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_1_WINS 1
#define GAME_STATE_PLAYER_2_WINS 2
#define GAME_STATE_TIE 3

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Define the current player
char current_player = PLAYER_1;

// Define the game state
int game_state = GAME_STATE_PLAYING;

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
int is_valid_move(int row, int col) {
  return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == ' ';
}

// Function to make a move
void make_move(int row, int col) {
  board[row][col] = current_player;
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
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == player) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - 1 - i] == player) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return 1;
  }

  return 0;
}

// Function to check if the game is tied
int is_tied() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

// Function to update the game state
void update_game_state() {
  if (has_won(PLAYER_1)) {
    game_state = GAME_STATE_PLAYER_1_WINS;
  } else if (has_won(PLAYER_2)) {
    game_state = GAME_STATE_PLAYER_2_WINS;
  } else if (is_tied()) {
    game_state = GAME_STATE_TIE;
  }
}

// Function to get the next player
char get_next_player() {
  return current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
}

// Function to play the game
void play_game() {
  init_board();
  print_board();

  while (game_state == GAME_STATE_PLAYING) {
    int row, col;

    // Get the player's move
    do {
      printf("Player %c, enter your move (row, column): ", current_player);
      scanf("%d %d", &row, &col);
    } while (!is_valid_move(row, col));

    // Make the move
    make_move(row, col);

    // Print the board
    print_board();

    // Update the game state
    update_game_state();

    // Change the current player
    current_player = get_next_player();
  }

  // Print the game result
  switch (game_state) {
  case GAME_STATE_PLAYER_1_WINS:
    printf("Player 1 wins!\n");
    break;
  case GAME_STATE_PLAYER_2_WINS:
    printf("Player 2 wins!\n");
    break;
  case GAME_STATE_TIE:
    printf("Tie!\n");
    break;
  }
}

int main() {
  srand(time(NULL));

  play_game();

  return 0;
}