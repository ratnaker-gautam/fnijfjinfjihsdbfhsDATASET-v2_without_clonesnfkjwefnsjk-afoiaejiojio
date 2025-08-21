//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the player symbols
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game states
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_1_WIN 1
#define GAME_STATE_PLAYER_2_WIN 2
#define GAME_STATE_DRAW 3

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
}

// Function to get the player's move
void get_player_move() {
  int row, col;
  printf("Enter the row and column of your move (e.g. 1 2): ");
  scanf("%d %d", &row, &col);
  board[row - 1][col - 1] = current_player;
}

// Function to check if the game is over
int check_game_over() {
  // Check if there is a winner in any row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return current_player == PLAYER_1 ? GAME_STATE_PLAYER_1_WIN : GAME_STATE_PLAYER_2_WIN;
    }
  }

  // Check if there is a winner in any column
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return current_player == PLAYER_1 ? GAME_STATE_PLAYER_1_WIN : GAME_STATE_PLAYER_2_WIN;
    }
  }

  // Check if there is a winner in any diagonal
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return current_player == PLAYER_1 ? GAME_STATE_PLAYER_1_WIN : GAME_STATE_PLAYER_2_WIN;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return current_player == PLAYER_1 ? GAME_STATE_PLAYER_1_WIN : GAME_STATE_PLAYER_2_WIN;
  }

  // Check if the board is full
  int full = 1;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        full = 0;
        break;
      }
    }
  }
  if (full) {
    return GAME_STATE_DRAW;
  }

  // Otherwise, the game is still playing
  return GAME_STATE_PLAYING;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // While the game is still playing
  while (game_state == GAME_STATE_PLAYING) {
    // Get the player's move
    get_player_move();

    // Print the game board
    print_board();

    // Check if the game is over
    game_state = check_game_over();
  }

  // Print the game result
  if (game_state == GAME_STATE_PLAYER_1_WIN) {
    printf("Player 1 wins!\n");
  } else if (game_state == GAME_STATE_PLAYER_2_WIN) {
    printf("Player 2 wins!\n");
  } else if (game_state == GAME_STATE_DRAW) {
    printf("Draw!\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}