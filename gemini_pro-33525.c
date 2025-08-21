//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the game board
#define BOARD_SIZE 9
char board[BOARD_SIZE][BOARD_SIZE];

// Define the players
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_DRAW 1
#define GAME_STATE_PLAYER_1_WIN 2
#define GAME_STATE_PLAYER_2_WIN 3

// Define the game functions
void print_board();
int check_game_state();
void get_player_move(char player);
void make_player_move(char player, int row, int col);
int check_winner(char player);

// Main game loop
int main() {
  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Initialize the game state
  int game_state = GAME_STATE_PLAYING;

  // Main game loop
  while (game_state == GAME_STATE_PLAYING) {
    // Print the game board
    print_board();

    // Get the player 1 move
    get_player_move(PLAYER_1);

    // Check if player 1 has won
    game_state = check_winner(PLAYER_1);

    // If player 1 has not won, get the player 2 move
    if (game_state == GAME_STATE_PLAYING) {
      get_player_move(PLAYER_2);

      // Check if player 2 has won
      game_state = check_winner(PLAYER_2);
    }
  }

  // Print the game result
  switch (game_state) {
    case GAME_STATE_DRAW:
      printf("The game ended in a draw.\n");
      break;
    case GAME_STATE_PLAYER_1_WIN:
      printf("Player 1 wins!\n");
      break;
    case GAME_STATE_PLAYER_2_WIN:
      printf("Player 2 wins!\n");
      break;
  }

  return 0;
}

// Print the game board
void print_board() {
  printf("   ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Check the game state
int check_game_state() {
  // Check if there is a winner
  if (check_winner(PLAYER_1) != GAME_STATE_PLAYING) {
    return GAME_STATE_PLAYER_1_WIN;
  } else if (check_winner(PLAYER_2) != GAME_STATE_PLAYING) {
    return GAME_STATE_PLAYER_2_WIN;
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

// Get the player move
void get_player_move(char player) {
  int row, col;

  // Get the player input
  printf("Player %c, enter your move (row, column): ", player);
  scanf("%d %d", &row, &col);

  // Validate the player input
  while (row < 1 || row > BOARD_SIZE || col < 1 || col > BOARD_SIZE || board[row - 1][col - 1] != ' ') {
    printf("Invalid move. Please enter a valid move (row, column): ");
    scanf("%d %d", &row, &col);
  }

  // Make the player move
  make_player_move(player, row - 1, col - 1);
}

// Make the player move
void make_player_move(char player, int row, int col) {
  board[row][col] = player;
}

// Check if the player has won
int check_winner(char player) {
  // Check the rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return GAME_STATE_PLAYER_1_WIN;
    }
  }

  // Check the columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[j][i] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return GAME_STATE_PLAYER_1_WIN;
    }
  }

  // Check the diagonals
  int count1 = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == player) {
      count1++;
    }
  }
  if (count1 == BOARD_SIZE) {
    return GAME_STATE_PLAYER_1_WIN;
  }

  int count2 = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - i - 1] == player) {
      count2++;
    }
  }
  if (count2 == BOARD_SIZE) {
    return GAME_STATE_PLAYER_1_WIN;
  }

  // Otherwise, the player has not won
  return GAME_STATE_PLAYING;
}